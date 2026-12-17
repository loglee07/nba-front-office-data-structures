#ifndef PLAYER_DATABASE_H
#define PLAYER_DATABASE_H

#include <cstddef>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Player.h"

// Stores every player and keeps them organized in four ways:
//   VECTOR             - the complete player collection
//   HASH TABLE         - finds a player by ID
//   BINARY SEARCH TREE - keeps players in rating order
//   HEAP               - gives the highest-rated free agent
class PlayerDatabase {
public:
    PlayerDatabase() = default;
    ~PlayerDatabase();

    // The database owns its tree nodes, so copying is not allowed.
    PlayerDatabase(const PlayerDatabase&) = delete;
    PlayerDatabase& operator=(const PlayerDatabase&) = delete;

    // Returns false if the player is not valid or the ID is already used.
    bool addPlayer(const Player& player);

    void removeLastPlayer();  // removes the newest player (for undo)

    // These return nullptr if there is no such player. Do not keep the pointer
    // after adding or removing players.
    const Player* findPlayer(int playerId) const;
    const Player* highestRatedFreeAgent() const;

    const std::vector<Player>& getAllPlayers() const;
    std::vector<Player> getPlayersByRating() const;  // lowest to highest

private:
    struct TreeNode {
        int rating;
        int playerId;
        TreeNode* left;
        TreeNode* right;
    };

    void insertNode(TreeNode*& node, const Player& player);
    void removeNewestNode(TreeNode*& node, const Player& player);
    void inOrder(const TreeNode* node, std::vector<Player>& result) const;
    void deleteTree(TreeNode* node);

    std::vector<Player> players;
    std::unordered_map<int, std::size_t> indexById;      // player ID -> vector index
    TreeNode* root = nullptr;
    std::priority_queue<std::pair<int, int>> freeAgents;  // (rating, player ID)
};

#endif
