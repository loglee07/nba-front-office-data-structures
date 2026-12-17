#include "Algorithms.h"

#include <cstddef>

void mergeSortByName(std::vector<Player>& players) {
    if (players.size() < 2) {
        return;  // zero or one player is already sorted
    }

    // Split the players into two halves and sort each half.
    std::vector<Player> left;
    std::vector<Player> right;
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (i < players.size() / 2) {
            left.push_back(players[i]);
        } else {
            right.push_back(players[i]);
        }
    }
    mergeSortByName(left);
    mergeSortByName(right);

    // Merge the halves by repeatedly taking the smaller front name.
    std::size_t l = 0;
    std::size_t r = 0;
    for (Player& slot : players) {
        if (r == right.size() || (l < left.size() && left[l].name <= right[r].name)) {
            slot = left[l++];
        } else {
            slot = right[r++];
        }
    }
}

const Player* binarySearchByName(const std::vector<Player>& sortedPlayers,
                                 const std::string& name) {
    std::size_t low = 0;
    std::size_t high = sortedPlayers.size();  // search the range [low, high)
    while (low < high) {
        const std::size_t middle = low + (high - low) / 2;
        if (sortedPlayers[middle].name == name) {
            return &sortedPlayers[middle];
        }
        if (sortedPlayers[middle].name < name) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return nullptr;
}
