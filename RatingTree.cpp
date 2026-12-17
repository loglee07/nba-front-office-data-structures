#include "RatingTree.h"

bool RatingTree::insert(int rating, int playerId) {
    // Walk down to the empty link where the new node belongs.
    std::unique_ptr<Node>* link = &root_;
    while (*link != nullptr) {
        Node& node = **link;
        if (rating == node.rating && playerId == node.playerId) {
            return false;
        }
        const bool goLeft = rating < node.rating ||
                            (rating == node.rating && playerId < node.playerId);
        link = goLeft ? &node.left : &node.right;
    }
    *link = std::make_unique<Node>(rating, playerId);
    ++size_;
    return true;
}

std::vector<int> RatingTree::inOrder() const {
    std::vector<int> result;
    inOrder(root_.get(), result);
    return result;
}

void RatingTree::inOrder(const Node* node, std::vector<int>& result) {
    if (node == nullptr) {
        return;
    }
    inOrder(node->left.get(), result);
    result.push_back(node->playerId);
    inOrder(node->right.get(), result);
}

std::vector<int> RatingTree::searchRange(int minRating, int maxRating) const {
    std::vector<int> result;
    searchRange(root_.get(), minRating, maxRating, result);
    return result;
}

void RatingTree::searchRange(const Node* node, int minRating, int maxRating,
                             std::vector<int>& result) {
    if (node == nullptr) {
        return;
    }
    // Skip a subtree when every rating in it must be outside the range.
    if (node->rating >= minRating) {
        searchRange(node->left.get(), minRating, maxRating, result);
    }
    if (node->rating >= minRating && node->rating <= maxRating) {
        result.push_back(node->playerId);
    }
    if (node->rating <= maxRating) {
        searchRange(node->right.get(), minRating, maxRating, result);
    }
}
