#include "TeamGraph.h"

#include <queue>
#include <unordered_set>

void TeamGraph::addConnection(const std::string& teamA, const std::string& teamB) {
    neighbors[teamA].push_back(teamB);
    neighbors[teamB].push_back(teamA);
}

std::vector<std::string> TeamGraph::getConnectedTeams(const std::string& start) const {
    std::vector<std::string> result;
    if (neighbors.count(start) == 0) {
        return result;
    }

    std::queue<std::string> toVisit;
    std::unordered_set<std::string> visited;
    toVisit.push(start);
    visited.insert(start);

    while (!toVisit.empty()) {
        const std::string current = toVisit.front();
        toVisit.pop();
        for (const std::string& next : neighbors.at(current)) {
            if (visited.count(next) == 0) {
                visited.insert(next);
                result.push_back(next);
                toVisit.push(next);
            }
        }
    }
    return result;
}
