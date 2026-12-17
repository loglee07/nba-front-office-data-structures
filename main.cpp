#include <iostream>
#include <string>
#include <vector>

#include "RosterManager.h"
#include "TeamGraph.h"

void printPlayers(const std::vector<Player>& players) {
    for (const Player& player : players) {
        std::cout << "  " << player.toString() << "\n";
    }
}

void printSearch(const RosterManager& manager, int playerId) {
    const Player* player = manager.getDatabase().findPlayer(playerId);
    std::cout << "Search for ID " << playerId << ": "
              << (player != nullptr ? player->toString() : "not found") << "\n";
}

int main() {
    std::cout << "NBA ROSTER ANALYZER\n";

    std::cout << "\n1. Create sample teams and players\n";
    RosterManager manager;
    const std::vector<std::string> teams = {"Celtics", "Knicks", "Heat", "Lakers"};
    for (const std::string& team : teams) {
        manager.addTeam(team);
    }
    // The players and ratings are fictional. An empty team means free agent.
    const std::vector<Player> samplePlayers = {
        {101, "Marcus Bell", "PG", 84, "Celtics"},
        {102, "Andre Whitlock", "C", 79, "Celtics"},
        {103, "Theo Ramsey", "SF", 88, "Knicks"},
        {104, "Jalen Ortiz", "SG", 76, "Knicks"},
        {105, "Chris Navarro", "PG", 85, "Heat"},
        {106, "Darius Cole", "PF", 74, "Heat"},
        {107, "Viktor Hale", "C", 91, "Lakers"},
        {108, "Malik Stone", "PF", 86, "Lakers"},
        {109, "Omar Whitfield", "SG", 82, ""},
        {110, "Tyler Brooks", "SF", 80, ""},
        {111, "Eli Vaughn", "PG", 73, ""},
    };
    std::cout << "Created " << teams.size() << " teams and " << samplePlayers.size()
              << " players\n";

    std::cout << "\n2. Add players to rosters (vector stores all players)\n";
    for (const Player& player : samplePlayers) {
        if (!manager.addPlayer(player)) {
            std::cout << "Could not add " << player.name << "\n";
        }
    }
    printPlayers(manager.getDatabase().getAllPlayers());

    std::cout << "\n3. Search by player ID (hash table)\n";
    printSearch(manager, 105);
    printSearch(manager, 999);

    std::cout << "\n4. Celtics roster, newest first (linked list)\n";
    printPlayers(manager.getRoster("Celtics"));

    std::cout << "\n5. Undo the latest player addition (stack)\n";
    manager.addPlayer({112, "Isaiah Grant", "SG", 81, "Celtics"});
    std::cout << "Celtics after adding Isaiah Grant:\n";
    printPlayers(manager.getRoster("Celtics"));
    manager.undoLastAdd();
    std::cout << "Celtics after undo:\n";
    printPlayers(manager.getRoster("Celtics"));

    std::cout << "\n6. Process scouting requests in order (queue)\n";
    manager.addScoutingRequest({"Celtics", 109});
    manager.addScoutingRequest({"Heat", 110});
    manager.addScoutingRequest({"Knicks", 107});
    while (manager.hasScoutingRequests()) {
        std::cout << "  " << manager.processNextRequest() << "\n";
    }

    std::cout << "\n7. Players from lowest to highest rating (binary search tree)\n";
    printPlayers(manager.getDatabase().getPlayersByRating());

    std::cout << "\n8. Highest-rated free agent (heap)\n";
    const Player* best = manager.getDatabase().highestRatedFreeAgent();
    std::cout << "  " << (best != nullptr ? best->toString() : "none") << "\n";

    std::cout << "\n9. Teams connected to the Celtics (graph, BFS)\n";
    TeamGraph graph;
    graph.addConnection("Celtics", "Knicks");
    graph.addConnection("Celtics", "Heat");
    graph.addConnection("Knicks", "Lakers");
    for (const std::string& team : graph.getConnectedTeams("Celtics")) {
        std::cout << "  " << team << "\n";
    }

    return 0;
}
