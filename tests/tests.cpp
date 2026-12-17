// Small test program that uses only the standard library. Run it with: make test
// It exits with code 1 if any check fails.

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "../RosterManager.h"

namespace {

int failedChecks = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            ++failedChecks;                                                     \
            std::cout << "    line " << __LINE__ << ": " << #condition << "\n"; \
        }                                                                       \
    } while (false)

// Two small teams plus two free agents, shared by most tests.
void fillSmallLeague(RosterManager& m) {
    m.addTeam("A");
    m.addTeam("B");
    m.addPlayer(Player(1, "Ann", "PG", 25, 80, 10.0, "A"));
    m.addPlayer(Player(2, "Bo", "C", 28, 85, 12.0, "B"));
    m.addPlayer(Player(3, "Cy", "SF", 30, 75, 5.0));
    m.addPlayer(Player(4, "Di", "SG", 22, 78, 4.0));
}

bool onTeam(const RosterManager& m, int playerId, const std::string& team) {
    // The database and the roster must agree.
    return m.findPlayer(playerId)->teamName() == team &&
           m.findTeam(team)->hasPlayer(playerId);
}

// ----- Hash table -----

void testLookupSuccess() {
    RosterManager m;
    fillSmallLeague(m);
    const Player* player = m.findPlayer(2);
    CHECK(player != nullptr);
    CHECK(player != nullptr && player->name() == "Bo" && player->overall() == 85);
}

void testLookupFailure() {
    RosterManager m;
    CHECK(m.findPlayer(1) == nullptr);  // empty database
    fillSmallLeague(m);
    CHECK(m.findPlayer(999) == nullptr);
}

void testDuplicateAndInvalidPlayersRejected() {
    RosterManager m;
    fillSmallLeague(m);
    CHECK(!m.addPlayer(Player(1, "Copy", "C", 20, 99, 1.0, "B")));
    CHECK(m.findPlayer(1)->name() == "Ann");
    CHECK(m.findTeam("B")->roster().size() == 1);
    CHECK(!m.addPlayer(Player(50, "TooGood", "C", 20, 150, 1.0)));
    CHECK(!m.addPlayer(Player(51, "Lost", "C", 20, 70, 1.0, "No Team")));
    CHECK(m.database().size() == 4);
    CHECK(m.ratingTree().size() == 4);
}

// ----- Rosters (vector) -----

void testRosterInsertion() {
    RosterManager m;
    fillSmallLeague(m);
    CHECK(m.signPlayer(3, "A"));
    CHECK(onTeam(m, 3, "A"));
    CHECK(m.findTeam("A")->roster().size() == 2);
    CHECK(m.findTeam("A")->totalSalary() == 15.0);
    CHECK(m.findTeam("A")->averageRating() == 77.5);
}

void testInvalidRosterMovesChangeNothing() {
    RosterManager m;
    fillSmallLeague(m);
    CHECK(!m.signPlayer(3, "No Team"));
    CHECK(!m.signPlayer(999, "A"));
    CHECK(!m.signPlayer(2, "A"));      // already on team B
    CHECK(!m.releasePlayer(3));        // already a free agent
    CHECK(!m.tradePlayers(1, 3));      // player 3 is a free agent
    CHECK(!m.tradePlayers(1, 1));      // same team
    CHECK(m.undoCount() == 0);
    CHECK(m.findTeam("A")->history().empty());
    CHECK(m.findPlayer(3)->isFreeAgent());
}

void testEmptyAndFullRosters() {
    RosterManager m;
    m.addTeam("A");
    CHECK(m.findTeam("A")->roster().empty());
    CHECK(m.findTeam("A")->averageRating() == 0.0);
    CHECK(m.findTeam("A")->totalSalary() == 0.0);

    const int limit = static_cast<int>(Team::MAX_ROSTER_SIZE);
    for (int id = 1; id <= limit; ++id) {
        CHECK(m.addPlayer(Player(id, "P", "C", 25, 70, 1.0, "A")));
    }
    m.addPlayer(Player(100, "Extra", "C", 25, 70, 1.0));
    CHECK(!m.signPlayer(100, "A"));

    // Undoing a release must fail safely if the open spot has been filled.
    CHECK(m.releasePlayer(1));
    CHECK(m.addPlayer(Player(101, "New", "C", 25, 70, 1.0, "A")));
    CHECK(!m.undoLast().has_value());
    CHECK(m.undoCount() == 1);
    CHECK(m.findPlayer(1)->isFreeAgent());
}

// ----- Linked list -----

void testLinkedListHistory() {
    RosterHistory list;
    CHECK(list.empty());
    CHECK(list.traverse().empty());
    list.append({TransactionType::Sign, 1, "Ann", "", "A"});
    list.append({TransactionType::Release, 1, "Ann", "A", ""});
    list.append({TransactionType::Trade, 1, "Ann", "A", "B", 2, "Bo"});
    const std::vector<std::string> expected = {"SIGN: Ann joins A",
                                               "RELEASE: Ann leaves A",
                                               "TRADE: Ann (A) for Bo (B)"};
    CHECK(list.size() == 3);
    CHECK(list.traverse() == expected);
}

void testTradeRecordedByBothTeams() {
    RosterManager m;
    fillSmallLeague(m);
    CHECK(m.tradePlayers(1, 2));
    CHECK(onTeam(m, 1, "B"));
    CHECK(onTeam(m, 2, "A"));
    CHECK(!m.findTeam("A")->hasPlayer(1));
    CHECK(m.findTeam("A")->history().size() == 1);
    CHECK(m.findTeam("B")->history().size() == 1);
}

// ----- Stack -----

void testUndoIsLastInFirstOut() {
    RosterManager m;
    fillSmallLeague(m);
    m.signPlayer(3, "A");
    m.releasePlayer(2);
    m.tradePlayers(1, 4);  // not allowed, so it must not reach the stack
    CHECK(m.undoCount() == 2);

    const auto first = m.undoLast();
    CHECK(first.has_value() && first->type == TransactionType::Release);
    CHECK(onTeam(m, 2, "B"));
    CHECK(onTeam(m, 3, "A"));  // the older signing is untouched

    const auto second = m.undoLast();
    CHECK(second.has_value() && second->type == TransactionType::Sign);
    CHECK(m.findPlayer(3)->isFreeAgent());
    CHECK(!m.findTeam("A")->hasPlayer(3));

    CHECK(!m.undoLast().has_value());  // the stack is now empty
    const std::vector<std::string> expected = {"SIGN: Cy joins A",
                                               "UNDO SIGN: Cy joins A"};
    CHECK(m.findTeam("A")->history().traverse() == expected);
}

void testUndoTrade() {
    RosterManager m;
    fillSmallLeague(m);
    m.tradePlayers(1, 2);
    CHECK(m.undoLast().has_value());
    CHECK(onTeam(m, 1, "A"));
    CHECK(onTeam(m, 2, "B"));
    CHECK(m.findTeam("A")->roster().size() == 1);
    CHECK(m.findTeam("B")->roster().size() == 1);
}

// ----- Queue -----

void testQueueIsFirstInFirstOut() {
    RosterManager m;
    fillSmallLeague(m);
    CHECK(!m.processNextRequest().has_value());
    m.submitRequest(TradeRequest::scouting("A", 3));
    m.submitRequest(TradeRequest::trade("A", 1, 2));
    m.submitRequest(TradeRequest::scouting("A", 999));
    CHECK(m.pendingRequestCount() == 3);

    const auto first = m.processNextRequest();
    const auto second = m.processNextRequest();
    const auto third = m.processNextRequest();
    CHECK(first.has_value() && first->request.targetPlayerId == 3);
    CHECK(second.has_value() && second->request.type == RequestType::TradeEvaluation);
    CHECK(third.has_value() && third->request.targetPlayerId == 999);
    CHECK(third.has_value() && !third->recommended);  // unknown player
    CHECK(m.pendingRequestCount() == 0);
}

void testTradeEvaluationRules() {
    RosterManager m;
    fillSmallLeague(m);
    const auto evaluate = [&m](int offered, int target) {
        m.submitRequest(TradeRequest::trade("A", offered, target));
        return m.processNextRequest()->recommended;
    };
    CHECK(!evaluate(1, 2));  // no connection between the teams
    m.connectTeams("A", "B", 9);
    CHECK(evaluate(1, 2));
    CHECK(!evaluate(2, 1));  // team A does not own player 2
    m.addPlayer(Player(5, "Ed", "C", 28, 99, 40.0, "B"));
    CHECK(!evaluate(1, 5));  // salary gap is too large
    m.addPlayer(Player(6, "Flo", "C", 28, 60, 10.0, "B"));
    CHECK(!evaluate(1, 6));  // gives up too much value
}

// ----- Binary search tree -----

void testTreeTraversalAndRangeSearch() {
    RatingTree tree;
    CHECK(tree.inOrder().empty());
    CHECK(tree.searchRange(0, 99).empty());
    tree.insert(80, 1);
    tree.insert(90, 2);
    tree.insert(70, 3);
    tree.insert(85, 4);
    tree.insert(80, 5);  // same rating as player 1
    tree.insert(75, 6);
    CHECK(!tree.insert(80, 1));  // exact duplicate
    CHECK(tree.size() == 6);
    CHECK((tree.inOrder() == std::vector<int>{3, 6, 1, 5, 4, 2}));
    CHECK((tree.searchRange(75, 85) == std::vector<int>{6, 1, 5, 4}));
    CHECK((tree.searchRange(80, 80) == std::vector<int>{1, 5}));
    CHECK(tree.searchRange(91, 99).empty());
    CHECK(tree.searchRange(85, 75).empty());  // backwards range
}

// ----- Heap -----

void testHeapPriorityOrder() {
    FreeAgentHeap heap;
    heap.push(Player(1, "Old", "C", 34, 82, 20.0));    // 82 + 0   - 6.0 = 76.0
    heap.push(Player(2, "Young", "C", 22, 79, 5.0));   // 79 + 4.0 - 1.5 = 81.5
    heap.push(Player(3, "Low", "C", 30, 60, 0.0));     // 60
    heap.push(Player(4, "Star", "C", 26, 92, 30.0));   // 92 + 2.0 - 9.0 = 85.0
    heap.push(Player(5, "Mid", "C", 30, 70, 0.0));     // 70
    CHECK(heap.top().id() == 4);
    std::vector<int> order;
    while (!heap.empty()) {
        order.push_back(heap.pop().id());
    }
    CHECK((order == std::vector<int>{4, 2, 1, 5, 3}));

    bool threw = false;
    try {
        heap.pop();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    CHECK(threw);
}

void testHeapOnlyContainsFreeAgents() {
    RosterManager m;
    fillSmallLeague(m);
    CHECK(m.rankFreeAgents().size() == 2);
    CHECK(m.rankFreeAgents().top().id() == 4);
    m.signPlayer(4, "A");
    CHECK(m.rankFreeAgents().size() == 1);
    CHECK(m.rankFreeAgents().top().id() == 3);
}

// ----- Graph -----

void testGraphTraversal() {
    TradeNetwork g;
    for (const char* team : {"A", "B", "C", "D", "Alone"}) {
        CHECK(g.addTeam(team));
    }
    CHECK(g.addConnection("A", "B", 8));
    CHECK(g.addConnection("A", "C", 2));
    CHECK(g.addConnection("B", "D", 6));
    CHECK(g.addConnection("C", "D", 9));  // makes a cycle
    CHECK(g.compatibility("B", "A") == 8);
    CHECK(g.neighbors("A").size() == 2);

    const auto all = g.connectedTeams("A");
    CHECK(all.size() == 3);
    CHECK(all.size() == 3 && all[0].team == "B" && all[0].steps == 1);
    CHECK(all.size() == 3 && all[1].team == "C" && all[1].steps == 1);
    CHECK(all.size() == 3 && all[2].team == "D" && all[2].steps == 2);

    // Without the weak A-C edge, C is only reachable through B and D.
    const auto strong = g.connectedTeams("A", 5);
    CHECK(strong.size() == 3 && strong[2].team == "C" && strong[2].steps == 3);

    CHECK(g.connectedTeams("Alone").empty());
}

void testGraphRejectsBadInput() {
    TradeNetwork g;
    g.addTeam("A");
    g.addTeam("B");
    CHECK(!g.addTeam("A"));
    CHECK(!g.addConnection("A", "Nowhere", 5));
    CHECK(!g.addConnection("A", "A", 5));
    CHECK(!g.addConnection("A", "B", 11));
    CHECK(g.addConnection("A", "B", 5));
    CHECK(!g.addConnection("B", "A", 7));  // already connected
    CHECK(g.connectedTeams("Nowhere").empty());
    CHECK(g.compatibility("Nowhere", "A") == 0);
}

// ----- File loading -----

void testLoadSampleData() {
    std::ifstream file("sample_data.txt");
    CHECK(file.is_open());
    RosterManager m;
    m.loadFromStream(file);
    CHECK(m.database().size() == 14);
    CHECK(onTeam(m, 101, "Boston Celtics"));
    CHECK(m.findPlayer(201) != nullptr && m.findPlayer(201)->isFreeAgent());
    CHECK(m.network().compatibility("Boston Celtics", "Miami Heat") == 8);
}

void testLoadRejectsMalformedLines() {
    const std::vector<std::string> badLines = {
        "PLAYER,1,Ann,PG,25,80x,10.0,", "PLAYER,1,Ann,PG", "TEAM,", "HELLO,1", ","};
    for (const std::string& bad : badLines) {
        RosterManager m;
        std::istringstream input("# comment\n" + bad + "\n");
        std::string message;
        try {
            m.loadFromStream(input);
        } catch (const std::runtime_error& error) {
            message = error.what();
        }
        CHECK(message.find("line 2") != std::string::npos);
    }
}

struct Test {
    const char* name;
    void (*run)();
};

const std::vector<Test> tests = {
    {"Hash table: successful player lookup", testLookupSuccess},
    {"Hash table: failed player lookup", testLookupFailure},
    {"Edge case: duplicate and invalid players", testDuplicateAndInvalidPlayersRejected},
    {"Vector: roster insertion", testRosterInsertion},
    {"Edge case: invalid roster moves change nothing", testInvalidRosterMovesChangeNothing},
    {"Edge case: empty and full rosters", testEmptyAndFullRosters},
    {"Linked list: insertion and traversal", testLinkedListHistory},
    {"Linked list: trade recorded by both teams", testTradeRecordedByBothTeams},
    {"Stack: undo is last in, first out", testUndoIsLastInFirstOut},
    {"Stack: undo a trade", testUndoTrade},
    {"Queue: requests are first in, first out", testQueueIsFirstInFirstOut},
    {"Queue: trade evaluation rules", testTradeEvaluationRules},
    {"BST: in-order traversal and range search", testTreeTraversalAndRangeSearch},
    {"Heap: highest priority first", testHeapPriorityOrder},
    {"Heap: contains only current free agents", testHeapOnlyContainsFreeAgents},
    {"Graph: BFS traversal", testGraphTraversal},
    {"Graph: nonexistent teams and bad edges", testGraphRejectsBadInput},
    {"File: sample data loads", testLoadSampleData},
    {"File: malformed lines are rejected", testLoadRejectsMalformedLines},
};

}  // namespace

int main() {
    int passed = 0;
    for (const Test& test : tests) {
        const int failuresBefore = failedChecks;
        test.run();
        const bool ok = failedChecks == failuresBefore;
        passed += ok ? 1 : 0;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << test.name << "\n";
    }
    std::cout << "\n" << passed << " of " << tests.size() << " tests passed\n";
    return failedChecks == 0 ? 0 : 1;
}
