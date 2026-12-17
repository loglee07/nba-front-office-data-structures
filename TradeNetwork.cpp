#include "TradeNetwork.h"

#include <queue>
#include <unordered_set>

bool TradeNetwork::addTeam(const std::string& team) {
    return adjacency_.emplace(team, std::vector<Edge>{}).second;
}

bool TradeNetwork::addConnection(const std::string& a, const std::string& b,
                                 int compatibilityScore) {
    if (!hasTeam(a) || !hasTeam(b) || a == b || compatibilityScore < MIN_WEIGHT ||
        compatibilityScore > MAX_WEIGHT || compatibility(a, b) != 0) {
        return false;
    }
    // The graph is undirected, so store the edge in both directions.
    adjacency_[a].push_back({b, compatibilityScore});
    adjacency_[b].push_back({a, compatibilityScore});
    return true;
}

bool TradeNetwork::hasTeam(const std::string& team) const {
    return adjacency_.count(team) > 0;
}

int TradeNetwork::compatibility(const std::string& a, const std::string& b) const {
    const auto it = adjacency_.find(a);
    if (it == adjacency_.end()) {
        return 0;
    }
    for (const Edge& edge : it->second) {
        if (edge.team == b) {
            return edge.compatibility;
        }
    }
    return 0;
}

std::vector<TradeNetwork::Edge> TradeNetwork::neighbors(const std::string& team) const {
    const auto it = adjacency_.find(team);
    return it == adjacency_.end() ? std::vector<Edge>{} : it->second;
}

std::vector<TradeNetwork::ReachableTeam> TradeNetwork::connectedTeams(
    const std::string& start, int minCompatibility) const {
    std::vector<ReachableTeam> result;
    if (!hasTeam(start)) {
        return result;
    }

    std::queue<ReachableTeam> frontier;
    std::unordered_set<std::string> visited;
    frontier.push({start, 0});
    visited.insert(start);

    while (!frontier.empty()) {
        const ReachableTeam current = frontier.front();
        frontier.pop();
        if (current.steps > 0) {
            result.push_back(current);
        }
        for (const Edge& edge : adjacency_.at(current.team)) {
            // insert().second is true only the first time a team is seen.
            if (edge.compatibility >= minCompatibility &&
                visited.insert(edge.team).second) {
                frontier.push({edge.team, current.steps + 1});
            }
        }
    }
    return result;
}
