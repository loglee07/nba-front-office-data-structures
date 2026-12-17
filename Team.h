#ifndef TEAM_H
#define TEAM_H

#include <vector>

#include "Player.h"

// An NBA team. The roster is a LINKED LIST of players.
class Team {
public:
    Team() = default;
    ~Team();

    // The team owns its nodes, so copying is not allowed.
    Team(const Team&) = delete;
    Team& operator=(const Team&) = delete;

    void addPlayer(const Player& player);  // insert at the head, O(1)
    bool removePlayer(int playerId);       // false if not on the roster, O(r)

    // Walks the list from head to tail, so the newest player comes first.
    std::vector<Player> getRoster() const;

private:
    struct Node {
        Player player;
        Node* next;
    };

    Node* head = nullptr;
};

#endif
