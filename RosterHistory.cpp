#include "RosterHistory.h"

std::string Transaction::describe() const {
    const std::string prefix = isUndo ? "UNDO " : "";
    switch (type) {
        case TransactionType::Sign:
            return prefix + "SIGN: " + playerName + " joins " + toTeam;
        case TransactionType::Release:
            return prefix + "RELEASE: " + playerName + " leaves " + fromTeam;
        case TransactionType::Trade:
            return prefix + "TRADE: " + playerName + " (" + fromTeam + ") for " +
                   otherPlayerName + " (" + toTeam + ")";
    }
    return prefix + "UNKNOWN";
}

RosterHistory::~RosterHistory() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
}

void RosterHistory::append(const Transaction& transaction) {
    Node* node = new Node{transaction, nullptr};
    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    ++size_;
}

std::vector<std::string> RosterHistory::traverse() const {
    std::vector<std::string> lines;
    for (const Node* current = head_; current != nullptr; current = current->next) {
        lines.push_back(current->data.describe());
    }
    return lines;
}
