#include "PlayerDatabase.h"

PlayerDatabase::~PlayerDatabase() {
    deleteTree(root);
}

bool PlayerDatabase::addPlayer(const Player& player) {
    if (!player.isValid() || indexById.count(player.id) > 0) {
        return false;
    }
    indexById[player.id] = players.size();
    players.push_back(player);
    insertNode(root, player);
    if (player.isFreeAgent()) {
        freeAgents.push({player.rating, player.id});
    }
    return true;
}

void PlayerDatabase::removeLastPlayer() {
    if (players.empty()) {
        return;
    }
    const Player removed = players.back();
    players.pop_back();
    indexById.erase(removed.id);
    removeNewestNode(root, removed);

    // A priority_queue can only remove its top item, so rebuild it instead.
    if (removed.isFreeAgent()) {
        freeAgents = {};
        for (const Player& player : players) {
            if (player.isFreeAgent()) {
                freeAgents.push({player.rating, player.id});
            }
        }
    }
}

const Player* PlayerDatabase::findPlayer(int playerId) const {
    auto found = indexById.find(playerId);
    if (found == indexById.end()) {
        return nullptr;
    }
    return &players[found->second];
}

const Player* PlayerDatabase::highestRatedFreeAgent() const {
    if (freeAgents.empty()) {
        return nullptr;
    }
    return findPlayer(freeAgents.top().second);
}

const std::vector<Player>& PlayerDatabase::getAllPlayers() const {
    return players;
}

std::vector<Player> PlayerDatabase::getPlayersByRating() const {
    std::vector<Player> result;
    inOrder(root, result);
    return result;
}

// Lower ratings go left. Equal or higher ratings go right.
void PlayerDatabase::insertNode(TreeNode*& node, const Player& player) {
    if (node == nullptr) {
        node = new TreeNode{player.rating, player.id, nullptr, nullptr};
    } else if (player.rating < node->rating) {
        insertNode(node->left, player);
    } else {
        insertNode(node->right, player);
    }
}

// The newest node is always a leaf because nothing has been inserted below it.
// That means it can be deleted without rearranging the rest of the tree.
void PlayerDatabase::removeNewestNode(TreeNode*& node, const Player& player) {
    if (node == nullptr) {
        return;
    }
    if (node->playerId == player.id) {
        delete node;
        node = nullptr;
    } else if (player.rating < node->rating) {
        removeNewestNode(node->left, player);
    } else {
        removeNewestNode(node->right, player);
    }
}

void PlayerDatabase::inOrder(const TreeNode* node, std::vector<Player>& result) const {
    if (node == nullptr) {
        return;
    }
    inOrder(node->left, result);
    result.push_back(*findPlayer(node->playerId));
    inOrder(node->right, result);
}

void PlayerDatabase::deleteTree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
