// End-to-end demonstration of the roster and trade decision tool.
// Usage: ./nba_tool [data file]      (default: sample_data.txt)

#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "RosterManager.h"

namespace {

void printStep(int number, const std::string& title) {
    std::cout << "\n=== STEP " << number << ": " << title << " ===\n";
}

void printRoster(const RosterManager& manager, const std::string& teamName) {
    const Team* team = manager.findTeam(teamName);
    if (team == nullptr) {
        std::cout << teamName << ": no such team\n";
        return;
    }
    std::cout << teamName << " roster (" << team->roster().size()
              << " players, payroll $" << team->totalSalary() << "M, average OVR "
              << team->averageRating() << ")\n";
    if (team->roster().empty()) {
        std::cout << "  (empty)\n";
    }
    for (const Player& player : team->roster()) {
        std::cout << "  " << player.summary() << "\n";
    }
}

void printHistory(const RosterManager& manager, const std::string& teamName) {
    std::cout << teamName << " history, oldest first:\n";
    const Team* team = manager.findTeam(teamName);
    if (team == nullptr || team->history().empty()) {
        std::cout << "  (no transactions)\n";
        return;
    }
    for (const std::string& line : team->history().traverse()) {
        std::cout << "  -> " << line << "\n";
    }
}

void printPlayers(const RosterManager& manager, const std::vector<int>& playerIds) {
    for (int id : playerIds) {
        std::cout << "  " << manager.findPlayer(id)->summary() << "\n";
    }
}

void signAndReport(RosterManager& manager, int playerId, const std::string& team) {
    const bool signedOk = manager.signPlayer(playerId, team);
    std::cout << "Sign player #" << playerId << " to " << team << ": "
              << (signedOk ? "success" : "not allowed") << "\n";
}

void searchAndReport(const RosterManager& manager, int playerId) {
    std::cout << "Search for ID " << playerId << ": ";
    if (const Player* player = manager.findPlayer(playerId)) {
        std::cout << "FOUND " << player->summary() << "\n";
    } else {
        std::cout << "NOT FOUND\n";
    }
}

void printConnections(const RosterManager& manager, const std::string& team,
                      int minCompatibility) {
    std::cout << "BFS from " << team << ", compatibility " << minCompatibility
              << " or higher:\n";
    const auto reachable = manager.network().connectedTeams(team, minCompatibility);
    if (reachable.empty()) {
        std::cout << "  (no connected teams)\n";
    }
    for (const auto& result : reachable) {
        std::cout << "  " << result.steps << " step(s): " << result.team << "\n";
    }
}

void runDemo(RosterManager& manager, std::istream& data) {
    const std::string celtics = "Boston Celtics";
    const std::string heat = "Miami Heat";
    const std::string jazz = "Utah Jazz";

    printStep(1, "Load players and teams (vector)");
    manager.loadFromStream(data);
    std::cout << "Loaded " << manager.database().size() << " players.\n";
    printRoster(manager, celtics);
    printRoster(manager, jazz);

    printStep(2, "Add players to a team roster (vector)");
    signAndReport(manager, 203, jazz);
    signAndReport(manager, 204, jazz);
    printRoster(manager, jazz);

    printStep(3, "Search for a player by ID (hash table)");
    searchAndReport(manager, 105);
    searchAndReport(manager, 999);

    printStep(4, "Record a trade (linked list + stack)");
    const bool traded = manager.tradePlayers(101, 105);
    std::cout << "Trade player #101 for player #105: "
              << (traded ? "success" : "not allowed") << "\n";
    printHistory(manager, celtics);
    printHistory(manager, jazz);
    std::cout << "Transactions on the undo stack: " << manager.undoCount() << "\n";
    printRoster(manager, celtics);

    printStep(5, "Undo the most recent transaction (stack)");
    if (const auto undone = manager.undoLast()) {
        std::cout << undone->describe() << "\n";
    } else {
        std::cout << "Nothing could be undone.\n";
    }
    std::cout << "Transactions on the undo stack: " << manager.undoCount() << "\n";
    printRoster(manager, celtics);
    printHistory(manager, celtics);

    printStep(6, "Process requests in arrival order (queue)");
    manager.submitRequest(TradeRequest::scouting(celtics, 201));
    manager.submitRequest(TradeRequest::trade(celtics, 101, 105));
    manager.submitRequest(TradeRequest::trade(celtics, 101, 103));
    std::cout << "Requests waiting: " << manager.pendingRequestCount() << "\n";
    while (const auto result = manager.processNextRequest()) {
        std::cout << result->request.describe() << "\n  " << result->report << "\n  "
                  << (result->recommended ? "RECOMMENDED" : "NOT RECOMMENDED") << "\n";
    }
    std::cout << "Requests waiting: " << manager.pendingRequestCount() << "\n";

    printStep(7, "Players by overall rating (binary search tree)");
    std::cout << "In-order traversal, lowest to highest:\n";
    printPlayers(manager, manager.ratingTree().inOrder());
    std::cout << "Range search, ratings 80 to 86:\n";
    printPlayers(manager, manager.ratingTree().searchRange(80, 86));

    printStep(8, "Highest-priority free agent (heap)");
    FreeAgentHeap freeAgents = manager.rankFreeAgents();
    if (freeAgents.empty()) {
        std::cout << "No free agents available.\n";
    } else {
        std::cout << "Top target: " << freeAgents.top().summary() << "\n";
        std::cout << "Full ranking:\n";
    }
    while (!freeAgents.empty()) {
        const Player player = freeAgents.pop();
        std::cout << "  score " << player.priorityScore() << "  " << player.summary()
                  << "\n";
    }

    printStep(9, "Connected trade partners (graph BFS)");
    printConnections(manager, celtics, TradeNetwork::MIN_WEIGHT);
    printConnections(manager, celtics, RosterManager::MIN_TRADE_COMPATIBILITY);
    printConnections(manager, jazz, TradeNetwork::MIN_WEIGHT);
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string path = argc > 1 ? argv[1] : "sample_data.txt";
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Error: could not open " << path << "\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(1);
    std::cout << "NBA FRONT OFFICE ROSTER AND TRADE DECISION TOOL\n";
    try {
        RosterManager manager;
        runDemo(manager, file);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    std::cout << "\nDemo complete.\n";
    return 0;
}
