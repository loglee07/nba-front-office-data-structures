#include "RosterManager.h"

void RosterManager::addTeam(const std::string& teamName) {
    teams[teamName];  // creates an empty team if the name is new
}

bool RosterManager::addPlayer(const Player& player) {
    if (!player.isFreeAgent() && teams.count(player.team) == 0) {
        return false;
    }
    if (!database.addPlayer(player)) {
        return false;
    }
    if (!player.isFreeAgent()) {
        teams[player.team].addPlayer(player);
    }
    addedPlayerIds.push(player.id);
    return true;
}

bool RosterManager::undoLastAdd() {
    if (addedPlayerIds.empty()) {
        return false;
    }
    const int playerId = addedPlayerIds.top();
    addedPlayerIds.pop();

    const Player* player = database.findPlayer(playerId);
    if (!player->isFreeAgent()) {
        teams[player->team].removePlayer(playerId);
    }
    database.removeLastPlayer();
    return true;
}

bool RosterManager::addScoutingRequest(const ScoutingRequest& request) {
    if (teams.count(request.team) == 0) {
        return false;
    }
    scoutingRequests.push(request);
    return true;
}

bool RosterManager::hasScoutingRequests() const {
    return !scoutingRequests.empty();
}

std::string RosterManager::processNextRequest() {
    if (scoutingRequests.empty()) {
        return "No scouting requests";
    }
    const ScoutingRequest request = scoutingRequests.front();
    scoutingRequests.pop();

    const Player* player = database.findPlayer(request.playerId);
    if (player == nullptr) {
        return request.team + " scouted unknown player #" +
               std::to_string(request.playerId);
    }
    return request.team + " scouted " + player->toString();
}

std::vector<Player> RosterManager::getRoster(const std::string& teamName) const {
    auto found = teams.find(teamName);
    if (found == teams.end()) {
        return {};
    }
    return found->second.getRoster();
}

const PlayerDatabase& RosterManager::getDatabase() const {
    return database;
}
