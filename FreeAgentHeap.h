#ifndef FREE_AGENT_HEAP_H
#define FREE_AGENT_HEAP_H

#include <cstddef>
#include <vector>

#include "Player.h"

// HEAP / PRIORITY QUEUE: a hand-written binary max-heap of players. The player
// with the highest Player::priorityScore() is always at index 0.
class FreeAgentHeap {
public:
    void push(const Player& player);

    // Highest-priority player. Throws std::out_of_range if the heap is empty.
    const Player& top() const;

    // Remove and return the highest-priority player.
    // Throws std::out_of_range if the heap is empty.
    Player pop();

    std::size_t size() const { return heap_.size(); }
    bool empty() const { return heap_.empty(); }

private:
    // True if a should be returned before b. Equal scores go to the lower ID.
    static bool higherPriority(const Player& a, const Player& b);

    void siftUp(std::size_t index);
    void siftDown(std::size_t index);

    // For index i: parent = (i - 1) / 2, children = 2i + 1 and 2i + 2.
    std::vector<Player> heap_;
};

#endif
