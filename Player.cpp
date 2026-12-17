#include "Player.h"

bool Player::isFreeAgent() const {
    return team.empty();
}

bool Player::isValid() const {
    return id > 0 && !name.empty() && rating >= 0 && rating <= 99;
}

std::string Player::toString() const {
    return "#" + std::to_string(id) + " " + name + ", " + position + ", rating " +
           std::to_string(rating) + ", " + (isFreeAgent() ? "Free Agent" : team);
}
