#ifndef TRADE_NETWORK_H
#define TRADE_NETWORK_H

#include <string>
#include <unordered_map>
#include <vector>

// GRAPH: an undirected weighted graph stored as an adjacency list.
// Each vertex is a team. Each edge weight is a trade compatibility score from
// 1 (poor fit) to 10 (excellent fit).
class TradeNetwork {
public:
    static constexpr int MIN_WEIGHT = 1;
    static constexpr int MAX_WEIGHT = 10;

    struct Edge {
        std::string team;
        int compatibility;
    };

    // One team found by the breadth-first search.
    struct ReachableTeam {
        std::string team;
        int steps;  // number of edges from the starting team
    };

    // Returns false if the team already exists.
    bool addTeam(const std::string& team);

    // Returns false if a team is missing, the teams are the same, the weight is
    // out of range, or the two teams are already connected.
    bool addConnection(const std::string& a, const std::string& b, int compatibility);

    bool hasTeam(const std::string& team) const;

    // Edge weight between two teams, or 0 if they are not directly connected.
    int compatibility(const std::string& a, const std::string& b) const;

    // Direct neighbors of a team. Empty if the team does not exist.
    std::vector<Edge> neighbors(const std::string& team) const;

    // BFS from start, following only edges whose weight is at least
    // minCompatibility. The starting team is not included in the result.
    // Empty if the team does not exist.
    std::vector<ReachableTeam> connectedTeams(const std::string& start,
                                              int minCompatibility = MIN_WEIGHT) const;

private:
    std::unordered_map<std::string, std::vector<Edge>> adjacency_;
};

#endif
