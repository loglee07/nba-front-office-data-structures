#ifndef PLAYER_DATABASE_H
#define PLAYER_DATABASE_H

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include "Player.h"

// Every player known to the program.
//   VECTOR:     stores the complete player dataset.
//   HASH TABLE: maps a player ID to that player's position in the vector.
class PlayerDatabase {
public:
    // Returns false if the record is invalid or the ID is already in use.
    bool addPlayer(const Player& player);

    // Average O(1) lookup. Returns nullptr if the ID does not exist.
    // The pointer is only safe to use until the next addPlayer call.
    const Player* findById(int playerId) const;

    // Returns false if the ID does not exist.
    bool setTeam(int playerId, const std::string& teamName);

    const std::vector<Player>& players() const { return players_; }
    std::size_t size() const { return players_.size(); }

private:
    std::vector<Player> players_;
    std::unordered_map<int, std::size_t> indexById_;
};

#endif
