#ifndef TEAM_GRAPH_H
#define TEAM_GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>

// GRAPH: each team is a vertex, and each edge joins two teams that are trade
// partners. Stored as an adjacency list.
class TeamGraph {
public:
    void addTeam(const std::string& team);

    // Connects two teams in both directions. Returns false if either team has not
    // been added or if both names are the same.
    bool addConnection(const std::string& teamA, const std::string& teamB);

    // Breadth-first search. Returns every team that can be reached from the
    // starting team, nearest first. The starting team is not included.
    std::vector<std::string> getConnectedTeams(const std::string& start) const;

private:
    std::unordered_map<std::string, std::vector<std::string>> neighbors;
};

#endif
