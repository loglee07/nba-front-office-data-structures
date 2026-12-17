#include "FreeAgentHeap.h"

#include <stdexcept>
#include <utility>

bool FreeAgentHeap::higherPriority(const Player& a, const Player& b) {
    const double scoreA = a.priorityScore();
    const double scoreB = b.priorityScore();
    if (scoreA != scoreB) {
        return scoreA > scoreB;
    }
    return a.id() < b.id();
}

void FreeAgentHeap::push(const Player& player) {
    heap_.push_back(player);
    siftUp(heap_.size() - 1);
}

const Player& FreeAgentHeap::top() const {
    if (heap_.empty()) {
        throw std::out_of_range("FreeAgentHeap is empty");
    }
    return heap_.front();
}

Player FreeAgentHeap::pop() {
    const Player best = top();
    // Move the last player to the root, then push it down to its place.
    std::swap(heap_.front(), heap_.back());
    heap_.pop_back();
    siftDown(0);
    return best;
}

void FreeAgentHeap::siftUp(std::size_t index) {
    while (index > 0) {
        const std::size_t parent = (index - 1) / 2;
        if (!higherPriority(heap_[index], heap_[parent])) {
            return;
        }
        std::swap(heap_[index], heap_[parent]);
        index = parent;
    }
}

void FreeAgentHeap::siftDown(std::size_t index) {
    while (true) {
        const std::size_t left = 2 * index + 1;
        const std::size_t right = left + 1;
        std::size_t best = index;
        if (left < heap_.size() && higherPriority(heap_[left], heap_[best])) {
            best = left;
        }
        if (right < heap_.size() && higherPriority(heap_[right], heap_[best])) {
            best = right;
        }
        if (best == index) {
            return;
        }
        std::swap(heap_[index], heap_[best]);
        index = best;
    }
}
