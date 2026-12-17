#ifndef ROSTER_HISTORY_H
#define ROSTER_HISTORY_H

#include <cstddef>
#include <string>
#include <vector>

enum class TransactionType { Sign, Release, Trade };

// Describes one roster change. The same record is written to the team's
// linked-list history and pushed on RosterManager's undo stack.
struct Transaction {
    TransactionType type;
    int playerId;
    std::string playerName;
    std::string fromTeam;  // empty = free agency
    std::string toTeam;    // empty = free agency

    // Only used by trades: the player who moves from toTeam to fromTeam.
    int otherPlayerId = 0;
    std::string otherPlayerName = "";

    // True when this history entry records that the change was undone.
    bool isUndo = false;

    std::string describe() const;
};

// LINKED LIST: a hand-written singly linked list holding one team's
// transactions from oldest to newest.
class RosterHistory {
public:
    RosterHistory() = default;
    ~RosterHistory();

    // The list owns its nodes, so copying is disabled to prevent double deletes.
    RosterHistory(const RosterHistory&) = delete;
    RosterHistory& operator=(const RosterHistory&) = delete;

    // Insert at the tail. O(1) because a tail pointer is kept.
    void append(const Transaction& transaction);

    // Walk the list from head to tail and return each description. O(n).
    std::vector<std::string> traverse() const;

    std::size_t size() const { return size_; }
    bool empty() const { return head_ == nullptr; }

private:
    struct Node {
        Transaction data;
        Node* next;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

#endif
