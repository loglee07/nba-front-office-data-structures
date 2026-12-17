#ifndef ROSTER_MANAGER_H
#define ROSTER_MANAGER_H

#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

#include "Player.h"
#include "PlayerDatabase.h"
#include "Team.h"

// A team's request to scout one player.
struct ScoutingRequest {
    std::string team;
    int playerId;
};

// Connects the player database and the team rosters.
//   STACK - IDs of added players, so the newest addition can be undone
//   QUEUE - scouting requests waiting to be processed
class RosterManager {
public:
    void addTeam(const std::string& teamName);

    // Returns false if the player is not valid, the ID is already used, or the
    // team does not exist.
    bool addPlayer(const Player& player);

    // Returns false if there is nothing to undo.
    bool undoLastAdd();

    // Returns false if the team does not exist.
    bool addScoutingRequest(const ScoutingRequest& request);

    bool hasScoutingRequests() const;
    std::string processNextRequest();  // returns a short report

    // Empty if the team does not exist.
    std::vector<Player> getRoster(const std::string& teamName) const;
    const PlayerDatabase& getDatabase() const;

private:
    PlayerDatabase database;
    std::unordered_map<std::string, Team> teams;  // team name -> team
    std::stack<int> addedPlayerIds;
    std::queue<ScoutingRequest> scoutingRequests;
};

#endif
