#include <iostream>
#include <string>
#include <vector>

#include "Algorithms.h"
#include "RosterManager.h"
#include "TeamGraph.h"

int failures = 0;

void check(bool passed, const std::string& testName) {
    std::cout << (passed ? "[PASS] " : "[FAIL] ") << testName << "\n";
    if (!passed) {
        ++failures;
    }
}

// One team, two rostered players, and two free agents.
void addSampleData(RosterManager& manager) {
    manager.addTeam("Celtics");
    manager.addPlayer({1, "Ann", "PG", 80, "Celtics"});
    manager.addPlayer({2, "Bo", "C", 90, "Celtics"});
    manager.addPlayer({3, "Cy", "SF", 70, ""});
    manager.addPlayer({4, "Di", "SG", 85, ""});
}

// Turns a list of players into a string of IDs such as "1 2 3 ".
std::string ids(const std::vector<Player>& players) {
    std::string result;
    for (const Player& player : players) {
        result += std::to_string(player.id) + " ";
    }
    return result;
}

void testSuccessfulSearch() {
    RosterManager manager;
    addSampleData(manager);
    const Player* player = manager.getDatabase().findPlayer(2);
    check(player != nullptr && player->name == "Bo", "Successful player search");
}

void testUnsuccessfulSearch() {
    RosterManager manager;
    addSampleData(manager);
    check(manager.getDatabase().findPlayer(999) == nullptr, "Unsuccessful player search");
}

void testRosterInsertion() {
    RosterManager manager;
    addSampleData(manager);
    const bool duplicateAdded = manager.addPlayer({1, "Copy", "C", 99, "Celtics"});
    const bool badTeamAdded = manager.addPlayer({5, "Ed", "C", 75, "No Team"});
    check(ids(manager.getRoster("Celtics")) == "2 1 " && !duplicateAdded && !badTeamAdded,
          "Roster insertion (linked list)");
}

void testUndo() {
    RosterManager manager;
    addSampleData(manager);
    manager.addPlayer({5, "Ed", "C", 95, "Celtics"});
    manager.undoLastAdd();  // removes Ed
    const bool edRemoved = manager.getDatabase().findPlayer(5) == nullptr &&
                           ids(manager.getRoster("Celtics")) == "2 1 " &&
                           ids(manager.getDatabase().getPlayersByRating()) == "3 1 4 2 ";
    manager.undoLastAdd();  // removes Di, the best free agent
    const bool diRemoved = manager.getDatabase().highestRatedFreeAgent()->id == 3;

    RosterManager emptyManager;
    check(edRemoved && diRemoved && !emptyManager.undoLastAdd(), "Undo player addition (stack)");
}

void testQueueOrder() {
    RosterManager manager;
    addSampleData(manager);
    manager.addScoutingRequest({"Celtics", 3});
    manager.addScoutingRequest({"Celtics", 4});
    const std::string first = manager.processNextRequest();
    const std::string second = manager.processNextRequest();
    check(first.find("Cy") != std::string::npos && second.find("Di") != std::string::npos &&
              !manager.hasScoutingRequests(),
          "Scouting request order (queue)");
}

void testTreeTraversal() {
    RosterManager manager;
    addSampleData(manager);
    check(ids(manager.getDatabase().getPlayersByRating()) == "3 1 4 2 ",
          "Rating order (binary search tree)");
}

void testHeapPriority() {
    RosterManager manager;
    addSampleData(manager);
    // Bo is rated higher, but is not a free agent.
    const Player* best = manager.getDatabase().highestRatedFreeAgent();
    check(best != nullptr && best->id == 4, "Highest-rated free agent (heap)");
}

void testGraphTraversal() {
    TeamGraph graph;
    for (const std::string& team : {"A", "B", "C", "D", "X", "Y"}) {
        graph.addTeam(team);
    }
    graph.addConnection("A", "B");
    graph.addConnection("A", "C");
    graph.addConnection("B", "D");
    graph.addConnection("C", "D");  // makes a cycle
    graph.addConnection("X", "Y");  // not connected to A
    const std::vector<std::string> expected = {"B", "C", "D"};
    check(graph.getConnectedTeams("A") == expected, "Connected teams (graph BFS)");
}

void testMergeSort() {
    std::vector<Player> players = {{1, "Di", "C", 70, ""},
                                   {2, "Bo", "C", 70, ""},
                                   {3, "Ed", "C", 70, ""},
                                   {4, "Ann", "C", 70, ""},
                                   {5, "Cy", "C", 70, ""}};
    mergeSortByName(players);
    std::vector<Player> empty;
    mergeSortByName(empty);
    check(ids(players) == "4 2 5 1 3 " && empty.empty(), "Sort by name (merge sort)");
}

void testBinarySearch() {
    const std::vector<Player> sorted = {
        {1, "Ann", "C", 70, ""}, {2, "Bo", "C", 70, ""}, {3, "Cy", "C", 70, ""}};
    bool allFound = true;
    for (const Player& player : sorted) {
        const Player* found = binarySearchByName(sorted, player.name);
        allFound = allFound && found != nullptr && found->id == player.id;
    }
    check(allFound && binarySearchByName(sorted, "Zed") == nullptr &&
              binarySearchByName({}, "Ann") == nullptr,
          "Search by name (binary search)");
}

void testBadInput() {
    RosterManager manager;
    addSampleData(manager);
    const bool anyPlayerAdded = manager.addPlayer({5, "High", "C", 100, ""}) ||
                                manager.addPlayer({5, "Low", "C", -1, ""}) ||
                                manager.addPlayer({-5, "Negative", "C", 70, ""}) ||
                                manager.addPlayer({5, "", "C", 70, ""});
    const bool requestAdded = manager.addScoutingRequest({"No Team", 3});

    TeamGraph graph;
    graph.addTeam("A");
    const bool connectionAdded = graph.addConnection("A", "No Team");

    check(!anyPlayerAdded && !requestAdded && !connectionAdded &&
              manager.getDatabase().getAllPlayers().size() == 4 &&
              !manager.hasScoutingRequests() && graph.getConnectedTeams("A").empty(),
          "Bad input rejected (error handling)");
}

int main() {
    testSuccessfulSearch();
    testUnsuccessfulSearch();
    testRosterInsertion();
    testUndo();
    testQueueOrder();
    testTreeTraversal();
    testHeapPriority();
    testGraphTraversal();
    testMergeSort();
    testBinarySearch();
    testBadInput();

    std::cout << (failures == 0 ? "All tests passed" : "Some tests failed") << "\n";
    return failures == 0 ? 0 : 1;
}
