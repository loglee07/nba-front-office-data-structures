#include "PlayerDatabase.h"

bool PlayerDatabase::addPlayer(const Player& player) {
    if (!player.isValid() || indexById_.count(player.id()) > 0) {
        return false;
    }
    indexById_[player.id()] = players_.size();
    players_.push_back(player);
    return true;
}

const Player* PlayerDatabase::findById(int playerId) const {
    const auto it = indexById_.find(playerId);
    if (it == indexById_.end()) {
        return nullptr;
    }
    return &players_[it->second];
}

bool PlayerDatabase::setTeam(int playerId, const std::string& teamName) {
    const auto it = indexById_.find(playerId);
    if (it == indexById_.end()) {
        return false;
    }
    players_[it->second].setTeamName(teamName);
    return true;
}
