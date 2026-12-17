#ifndef TEAM_H
#define TEAM_H

#include <cstddef>
#include <string>
#include <vector>

#include "Player.h"
#include "RosterHistory.h"

// An NBA team: its current players (VECTOR) and its transaction log (LINKED LIST).
class Team {
public:
    static constexpr std::size_t MAX_ROSTER_SIZE = 15;

    explicit Team(std::string name);

    const std::string& name() const { return name_; }
    const std::vector<Player>& roster() const { return roster_; }
    RosterHistory& history() { return history_; }
    const RosterHistory& history() const { return history_; }

    // Returns false if the roster is full or the player is already on it.
    bool addPlayer(const Player& player);

    // Returns false if the player is not on this roster.
    bool removePlayer(int playerId);

    bool hasPlayer(int playerId) const;
    bool isFull() const { return roster_.size() >= MAX_ROSTER_SIZE; }

    // Both return 0 for an empty roster.
    double totalSalary() const;
    double averageRating() const;

private:
    std::string name_;
    std::vector<Player> roster_;
    RosterHistory history_;
};

#endif
