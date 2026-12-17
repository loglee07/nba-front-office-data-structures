#include "RosterManager.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

std::vector<std::string> splitByComma(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }
    // getline does not report an empty field after a trailing comma.
    if (!line.empty() && line.back() == ',') {
        fields.push_back("");
    }
    return fields;
}

// Like std::stod, but also rejects extra text after the number ("85x").
double parseDouble(const std::string& text) {
    std::size_t used = 0;
    const double value = std::stod(text, &used);
    if (used != text.size()) {
        throw std::invalid_argument("not a number: " + text);
    }
    return value;
}

int parseInt(const std::string& text) {
    std::size_t used = 0;
    const int value = std::stoi(text, &used);
    if (used != text.size()) {
        throw std::invalid_argument("not a whole number: " + text);
    }
    return value;
}

}  // namespace

// ---------------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------------

void RosterManager::loadFromStream(std::istream& input) {
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();  // accept files saved on Windows
        }
        if (line.empty() || line[0] == '#') {
            continue;
        }

        const std::vector<std::string> f = splitByComma(line);
        bool ok = false;
        try {
            if (f[0] == "TEAM" && f.size() == 2) {
                ok = addTeam(f[1]);
            } else if (f[0] == "PLAYER" && f.size() == 8) {
                ok = addPlayer(Player(parseInt(f[1]), f[2], f[3], parseInt(f[4]),
                                      parseInt(f[5]), parseDouble(f[6]), f[7]));
            } else if (f[0] == "LINK" && f.size() == 4) {
                ok = connectTeams(f[1], f[2], parseInt(f[3]));
            }
        } catch (const std::logic_error&) {
            ok = false;  // a number was malformed or out of range
        }
        if (!ok) {
            throw std::runtime_error("Invalid data on line " +
                                     std::to_string(lineNumber) + ": " + line);
        }
    }
}

bool RosterManager::addTeam(const std::string& name) {
    if (name.empty() || !teams_.try_emplace(name, name).second) {
        return false;
    }
    network_.addTeam(name);
    return true;
}

bool RosterManager::addPlayer(const Player& player) {
    Team* team = nullptr;
    if (!player.isFreeAgent()) {
        team = findTeamMutable(player.teamName());
        if (team == nullptr || team->isFull()) {
            return false;
        }
    }
    if (!database_.addPlayer(player)) {
        return false;
    }
    ratingTree_.insert(player.overall(), player.id());
    if (team != nullptr) {
        team->addPlayer(player);
    }
    return true;
}

bool RosterManager::connectTeams(const std::string& a, const std::string& b,
                                 int compatibility) {
    return network_.addConnection(a, b, compatibility);
}

// ---------------------------------------------------------------------------
// Lookup
// ---------------------------------------------------------------------------

const Team* RosterManager::findTeam(const std::string& name) const {
    const auto it = teams_.find(name);
    return it == teams_.end() ? nullptr : &it->second;
}

Team* RosterManager::findTeamMutable(const std::string& name) {
    const auto it = teams_.find(name);
    return it == teams_.end() ? nullptr : &it->second;
}

// ---------------------------------------------------------------------------
// Roster changes
// ---------------------------------------------------------------------------

void RosterManager::detachPlayer(int playerId) {
    const Player* player = database_.findById(playerId);
    if (Team* team = findTeamMutable(player->teamName())) {
        team->removePlayer(playerId);
    }
    database_.setTeam(playerId, "");
}

void RosterManager::attachPlayer(int playerId, const std::string& teamName) {
    database_.setTeam(playerId, teamName);
    if (Team* team = findTeamMutable(teamName)) {
        team->addPlayer(*database_.findById(playerId));
    }
}

void RosterManager::recordHistory(const Transaction& transaction) {
    if (Team* from = findTeamMutable(transaction.fromTeam)) {
        from->history().append(transaction);
    }
    if (Team* to = findTeamMutable(transaction.toTeam)) {
        to->history().append(transaction);
    }
}

bool RosterManager::signPlayer(int playerId, const std::string& teamName) {
    const Player* player = findPlayer(playerId);
    const Team* team = findTeam(teamName);
    if (player == nullptr || team == nullptr || !player->isFreeAgent() ||
        team->isFull()) {
        return false;
    }
    const Transaction change{TransactionType::Sign, playerId, player->name(), "", teamName};
    attachPlayer(playerId, teamName);
    recordHistory(change);
    undoStack_.push(change);
    return true;
}

bool RosterManager::releasePlayer(int playerId) {
    const Player* player = findPlayer(playerId);
    if (player == nullptr || player->isFreeAgent()) {
        return false;
    }
    const Transaction change{TransactionType::Release, playerId, player->name(),
                             player->teamName(), ""};
    detachPlayer(playerId);
    recordHistory(change);
    undoStack_.push(change);
    return true;
}

bool RosterManager::tradePlayers(int firstPlayerId, int secondPlayerId) {
    const Player* first = findPlayer(firstPlayerId);
    const Player* second = findPlayer(secondPlayerId);
    if (first == nullptr || second == nullptr || first->isFreeAgent() ||
        second->isFreeAgent() || first->teamName() == second->teamName()) {
        return false;
    }
    const Transaction change{TransactionType::Trade, firstPlayerId, first->name(),
                             first->teamName(), second->teamName(),
                             secondPlayerId, second->name()};
    // Detach both first so a trade between two full rosters still works.
    detachPlayer(firstPlayerId);
    detachPlayer(secondPlayerId);
    attachPlayer(firstPlayerId, change.toTeam);
    attachPlayer(secondPlayerId, change.fromTeam);
    recordHistory(change);
    undoStack_.push(change);
    return true;
}

std::optional<Transaction> RosterManager::undoLast() {
    if (undoStack_.empty()) {
        return std::nullopt;
    }
    Transaction change = undoStack_.top();

    // Undoing a release needs an open roster spot. Someone may have filled it
    // with addPlayer since then, so check before changing anything.
    if (change.type == TransactionType::Release && findTeam(change.fromTeam)->isFull()) {
        return std::nullopt;
    }
    undoStack_.pop();

    detachPlayer(change.playerId);
    if (change.type == TransactionType::Trade) {
        detachPlayer(change.otherPlayerId);
        attachPlayer(change.otherPlayerId, change.toTeam);
    }
    attachPlayer(change.playerId, change.fromTeam);

    // The history is a permanent log, so add an UNDO entry instead of erasing.
    change.isUndo = true;
    recordHistory(change);
    return change;
}

// ---------------------------------------------------------------------------
// Requests
// ---------------------------------------------------------------------------

void RosterManager::submitRequest(const TradeRequest& request) {
    requests_.push(request);
}

std::optional<RequestResult> RosterManager::processNextRequest() {
    if (requests_.empty()) {
        return std::nullopt;
    }
    const TradeRequest request = requests_.front();
    requests_.pop();
    return request.type == RequestType::Scouting ? evaluateScouting(request)
                                                 : evaluateTrade(request);
}

RequestResult RosterManager::evaluateScouting(const TradeRequest& request) const {
    const Player* target = findPlayer(request.targetPlayerId);
    const Team* team = findTeam(request.requestingTeam);
    if (target == nullptr || team == nullptr) {
        return {request, false, "Unknown player or team."};
    }

    // Recommend anyone who would raise the team's average rating.
    const double average = team->averageRating();
    const bool recommended = target->overall() > average;
    std::ostringstream report;
    report << std::fixed << std::setprecision(1) << target->name() << " ("
           << target->position() << ", OVR " << target->overall()
           << ", priority score " << target->priorityScore() << ") vs. team average "
           << average;
    return {request, recommended, report.str()};
}

RequestResult RosterManager::evaluateTrade(const TradeRequest& request) const {
    const Player* offered = findPlayer(request.offeredPlayerId);
    const Player* target = findPlayer(request.targetPlayerId);
    if (offered == nullptr || target == nullptr ||
        findTeam(request.requestingTeam) == nullptr) {
        return {request, false, "Unknown player or team."};
    }
    if (offered->teamName() != request.requestingTeam) {
        return {request, false, offered->name() + " is not on the requesting team."};
    }
    if (target->isFreeAgent() || target->teamName() == request.requestingTeam) {
        return {request, false, target->name() + " is not on another team."};
    }

    // Three checks: do the teams fit, do the salaries match, and does the
    // requesting team avoid giving up too much value?
    const int fit = network_.compatibility(offered->teamName(), target->teamName());
    const double salaryGap = std::abs(offered->salary() - target->salary());
    const double valueChange = target->priorityScore() - offered->priorityScore();
    const bool recommended = fit >= MIN_TRADE_COMPATIBILITY &&
                             salaryGap <= MAX_SALARY_GAP_MILLIONS &&
                             valueChange >= -MAX_PRIORITY_LOSS;

    std::ostringstream report;
    report << std::fixed << std::setprecision(1) << offered->name() << " for "
           << target->name() << ": compatibility " << fit << "/10, salary gap $"
           << salaryGap << "M, value change " << std::showpos << valueChange;
    return {request, recommended, report.str()};
}

// ---------------------------------------------------------------------------
// Rankings
// ---------------------------------------------------------------------------

FreeAgentHeap RosterManager::rankFreeAgents() const {
    FreeAgentHeap heap;
    for (const Player& player : database_.players()) {
        if (player.isFreeAgent()) {
            heap.push(player);
        }
    }
    return heap;
}
