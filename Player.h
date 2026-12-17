#ifndef PLAYER_H
#define PLAYER_H

#include <string>

// One NBA player. An empty team name means the player is a free agent.
struct Player {
    int id;
    std::string name;
    std::string position;
    int rating;
    std::string team;

    bool isFreeAgent() const;
    bool isValid() const;  // positive ID, a name, and a rating from 0 to 99
    std::string toString() const;
};

#endif
