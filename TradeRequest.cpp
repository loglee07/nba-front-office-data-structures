#include "TradeRequest.h"

TradeRequest TradeRequest::scouting(const std::string& team, int targetPlayerId) {
    return {RequestType::Scouting, team, targetPlayerId, 0};
}

TradeRequest TradeRequest::trade(const std::string& team, int offeredPlayerId,
                                 int targetPlayerId) {
    return {RequestType::TradeEvaluation, team, targetPlayerId, offeredPlayerId};
}

std::string TradeRequest::describe() const {
    if (type == RequestType::Scouting) {
        return "SCOUT: " + requestingTeam + " wants a report on player #" +
               std::to_string(targetPlayerId);
    }
    return "TRADE CHECK: " + requestingTeam + " offers player #" +
           std::to_string(offeredPlayerId) + " for player #" +
           std::to_string(targetPlayerId);
}
