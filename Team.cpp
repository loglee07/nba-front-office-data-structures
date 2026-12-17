#include "Team.h"

Team::~Team() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

void Team::addPlayer(const Player& player) {
    head = new Node{player, head};
}

bool Team::removePlayer(int playerId) {
    Node* previous = nullptr;
    Node* current = head;
    while (current != nullptr && current->player.id != playerId) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }
    delete current;
    return true;
}

std::vector<Player> Team::getRoster() const {
    std::vector<Player> roster;
    for (Node* current = head; current != nullptr; current = current->next) {
        roster.push_back(current->player);
    }
    return roster;
}
