#ifndef TRADE_REQUEST_H
#define TRADE_REQUEST_H

#include <string>

enum class RequestType { Scouting, TradeEvaluation };

// A job waiting in RosterManager's request queue.
struct TradeRequest {
    RequestType type;
    std::string requestingTeam;
    int targetPlayerId;
    int offeredPlayerId;  // 0 for scouting requests

    // Ask for a report on one player.
    static TradeRequest scouting(const std::string& team, int targetPlayerId);

    // Ask whether a one-for-one trade makes sense for the requesting team.
    static TradeRequest trade(const std::string& team, int offeredPlayerId,
                              int targetPlayerId);

    std::string describe() const;
};

// The answer produced when a request is processed.
struct RequestResult {
    TradeRequest request;
    bool recommended;
    std::string report;
};

#endif
