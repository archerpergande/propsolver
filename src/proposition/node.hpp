#ifndef __PROPOSITION_NODE_H
#define __PROPOSITION_NODE_H

#include <vector>
#include <memory>
#include <unordered_map>
#include <unordered_set>

#include "token/token.hpp"

// helper class for creating an expression tree given tokens
class Node {
public:

    /*
     * Sub-classes
     */

    class Deduper;

    /*
     * Constructors
     */

    Node();
    Node(const Token& tok,  std::shared_ptr<Node> l = nullptr, std::shared_ptr<Node> r = nullptr);

    /*
     * Accessors
     */

    // get left pointer
    const std::shared_ptr<Node>& left() const;

    // get right pointer
    const std::shared_ptr<Node>& right() const;

    // check if current node is a leaf
    bool leaf() const;

    // returns a hash of the tree at the given node
    size_t hash() const;

    // returns the interal token
    Token token() const;

    std::string str() const;

private:
    std::shared_ptr<Node> l_;
    std::shared_ptr<Node> r_;
    Token tok_;
    size_t hash_;

    static size_t generateHash(const Token& tok, Node* l, Node* r);
};

/*
 * Node deduplication factory
 * Produces nodes for a propositional tree
 */
class Node::Deduper {
public:
    Deduper() : cache_() {}

    // returns true if the two nodes are structurally equal
    static bool equal(const Node& a, const Node& b);

    // produces deduplicated nodes
    std::shared_ptr<Node> makeNode(const Token& tok, std::shared_ptr<Node> l = nullptr, std::shared_ptr<Node> r = nullptr);
private:
    /*
     * Helpers for unordered set cache
     * use is_transparent to enable lookup for
     * Node and shared_ptr<Node>
     */

    // helper hash generator for cache
    struct NodeHash {
        size_t operator()(const std::shared_ptr<Node>& node) const {
            return node->hash();
        }
    };

    // helper comparision functions for cache
    struct NodeEqual {
        bool operator()(const std::shared_ptr<Node>& a, const std::shared_ptr<Node>& b) const {
            return Deduper::equal(*a, *b);
        }
    };

    // internal cache
    std::unordered_set<std::shared_ptr<Node>, NodeHash, NodeEqual> cache_;
};

#endif //__PROPOSITION_NODE_H