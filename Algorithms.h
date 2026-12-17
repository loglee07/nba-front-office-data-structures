#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>
#include <vector>

#include "Player.h"

// MERGE SORT: puts the players in alphabetical order by name. O(n log n).
void mergeSortByName(std::vector<Player>& players);

// BINARY SEARCH: finds a player by exact name. The vector must already be sorted
// by name. Returns nullptr if the name is not found. O(log n).
const Player* binarySearchByName(const std::vector<Player>& sortedPlayers,
                                 const std::string& name);

#endif
