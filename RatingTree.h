#ifndef RATING_TREE_H
#define RATING_TREE_H

#include <cstddef>
#include <memory>
#include <vector>

// BINARY SEARCH TREE: orders players by overall rating. Nodes store the player
// ID rather than the whole record, so a roster move never makes the tree stale.
// Players with equal ratings are ordered by ID.
class RatingTree {
public:
    // Returns false if this exact rating/ID pair is already in the tree.
    bool insert(int rating, int playerId);

    // Player IDs from lowest rating to highest.
    std::vector<int> inOrder() const;

    // Player IDs with minRating <= rating <= maxRating, lowest first.
    std::vector<int> searchRange(int minRating, int maxRating) const;

    std::size_t size() const { return size_; }

private:
    struct Node {
        int rating;
        int playerId;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;

        Node(int r, int id) : rating(r), playerId(id) {}
    };

    static void inOrder(const Node* node, std::vector<int>& result);
    static void searchRange(const Node* node, int minRating, int maxRating,
                            std::vector<int>& result);

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
};

#endif
