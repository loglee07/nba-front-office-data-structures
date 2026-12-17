#ifndef ROSTER_MANAGER_H
#define ROSTER_MANAGER_H

#include <cstddef>
#include <istream>
#include <optional>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

#include "FreeAgentHeap.h"
#include "PlayerDatabase.h"
#include "RatingTree.h"
#include "Team.h"
#include "TradeNetwork.h"
#include "TradeRequest.h"

// Connects all of the data structures. Every roster change goes through this
// class so the database, team rosters, histories, and undo stack stay in sync.
class RosterManager {
public:
    // Limits used when evaluating a trade.
    static constexpr int MIN_TRADE_COMPATIBILITY = 5;
    static constexpr double MAX_SALARY_GAP_MILLIONS = 5.0;
    static constexpr double MAX_PRIORITY_LOSS = 3.0;

    // ----- Setup -----

    // Reads the format described in sample_data.txt. Throws std::runtime_error
    // with the line number if a line cannot be used.
    void loadFromStream(std::istream& input);

    // Returns false if the name is empty or the team already exists.
    bool addTeam(const std::string& name);

    // Adds a player to the database and rating tree, and to a roster if the
    // player has a team. Returns false for an invalid record, a duplicate ID,
    // an unknown team, or a full roster.
    bool addPlayer(const Player& player);

    bool connectTeams(const std::string& a, const std::string& b, int compatibility);

    // ----- Lookup (nullptr if not found) -----

    const Player* findPlayer(int playerId) const { return database_.findById(playerId); }
    const Team* findTeam(const std::string& name) const;

    const PlayerDatabase& database() const { return database_; }
    const RatingTree& ratingTree() const { return ratingTree_; }
    const TradeNetwork& network() const { return network_; }

    // ----- Roster changes (return false and change nothing if not allowed) -----

    bool signPlayer(int playerId, const std::string& teamName);
    bool releasePlayer(int playerId);
    bool tradePlayers(int firstPlayerId, int secondPlayerId);

    // Reverses the most recent change and returns it. Returns std::nullopt if
    // there is nothing to undo or the change can no longer be reversed.
    std::optional<Transaction> undoLast();
    std::size_t undoCount() const { return undoStack_.size(); }

    // ----- Requests, handled first in, first out -----

    void submitRequest(const TradeRequest& request);
    std::size_t pendingRequestCount() const { return requests_.size(); }

    // Returns std::nullopt if the queue is empty.
    std::optional<RequestResult> processNextRequest();

    // ----- Rankings -----

    // Builds a heap from the players who are free agents right now.
    FreeAgentHeap rankFreeAgents() const;

private:
    Team* findTeamMutable(const std::string& name);

    // Take a player off their current roster (if any) and make them a free agent.
    void detachPlayer(int playerId);
    // Put a detached player on a team. An empty name leaves them a free agent.
    void attachPlayer(int playerId, const std::string& teamName);

    // Write the transaction to the history of every team involved.
    void recordHistory(const Transaction& transaction);

    RequestResult evaluateScouting(const TradeRequest& request) const;
    RequestResult evaluateTrade(const TradeRequest& request) const;

    PlayerDatabase database_;                      // vector + hash table
    RatingTree ratingTree_;                        // binary search tree
    TradeNetwork network_;                         // graph
    std::unordered_map<std::string, Team> teams_;  // hash table, team name -> team
    std::stack<Transaction> undoStack_;            // STACK: last in, first out
    std::queue<TradeRequest> requests_;            // QUEUE: first in, first out
};

#endif
