#include "Player.h"

bool Player::isFreeAgent() const {
    return team.empty();
}

std::string Player::toString() const {
    return "#" + std::to_string(id) + " " + name + ", " + position + ", rating " +
           std::to_string(rating) + ", " + (isFreeAgent() ? "Free Agent" : team);
}
