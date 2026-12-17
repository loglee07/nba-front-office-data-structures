#include "Team.h"

#include <utility>

Team::Team(std::string name) : name_(std::move(name)) {}

bool Team::addPlayer(const Player& player) {
    if (isFull() || hasPlayer(player.id())) {
        return false;
    }
    roster_.push_back(player);
    return true;
}

bool Team::removePlayer(int playerId) {
    for (auto it = roster_.begin(); it != roster_.end(); ++it) {
        if (it->id() == playerId) {
            roster_.erase(it);
            return true;
        }
    }
    return false;
}

bool Team::hasPlayer(int playerId) const {
    for (const Player& player : roster_) {
        if (player.id() == playerId) {
            return true;
        }
    }
    return false;
}

double Team::totalSalary() const {
    double total = 0.0;
    for (const Player& player : roster_) {
        total += player.salary();
    }
    return total;
}

double Team::averageRating() const {
    if (roster_.empty()) {
        return 0.0;
    }
    double total = 0.0;
    for (const Player& player : roster_) {
        total += player.overall();
    }
    return total / static_cast<double>(roster_.size());
}
