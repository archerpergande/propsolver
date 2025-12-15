// move node stuff here
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

#include "node.hpp"

using namespace std;

/*
 * Static
 */

// dfs helper to generate strings
static void strDfs(const Node* node, string& str) {
    bool addParen = false;

    if (!node) {
        return;
    }
    if (node->left() || node->right()) {
        addParen = true;
    }

    // add left side
    if (addParen) str += "(";
    strDfs(node->left().get(), str);

    // add cur (middle)
    string_view lexeme = node->token().lexeme();

    if (node->left()) str += " ";
    str += (!lexeme.empty()) ? lexeme : node->token().name();
    if (node->right() && node->token().arity() == Token::Arity::Binary) str += " ";

    // add right side
    strDfs(node->right().get(), str);
    if (addParen) str += ")";
}

// hash combine from boost library
template <typename T>
static inline void hash_combine(std::size_t & seed, const T & v) {
    std::hash<T> hasher;
    seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

// hashing generation logic
size_t Node::generateHash(const Token& tok, Node* l, Node* r) {
    size_t seed;
    
    // determine seed
    // variables use their strings
    // others just use their type
    if (tok.type() == Token::Type::Variable) {
        seed = std::hash<string_view>()(tok.lexeme());
    }
    else {
        seed = static_cast<size_t>(tok.type());
    }

    // commutative logic
    if (tok.isCommutative() && l && r && r->hash() < l->hash()) {
        swap(l, r);
    }

    // hash children
    if (l) {
        hash_combine(seed, l->hash());
    }
    if (r) {
        hash_combine(seed, r->hash());
    }

    return seed;
}

/*
 * Constructors
 */

Node::Node() : l_(), r_(), tok_(), hash_(0) {}

Node::Node(const Token& tok, shared_ptr<Node> l, shared_ptr<Node> r)
    : l_(l), r_(r), tok_(tok)
{
    hash_ = generateHash(tok_, l_.get(), r_.get());
}

/*
 * Accessors
 */

// get left pointer
const std::shared_ptr<Node>& Node::left() const {
    return l_;
}

// get right pointer
const std::shared_ptr<Node>& Node::right() const {
    return r_;
}

// check if current node is a leaf
bool Node::leaf() const {
    return (l_ == nullptr && r_ == nullptr);
}

size_t Node::hash() const {
    return hash_;
}

Token Node::token() const {
    return tok_;
}

string Node::str() const {
    string result;

    // depth first search to add all lexemes
    strDfs(this, result);
    return result;
}

/*
 * Deduper
 */

// compares two node trees and returns if they are structrually equal
bool Node::Deduper::equal(const Node& a, const Node& b) {
    // compare roots
    if (&a == &b) return true;
    if (a.tok_ != b.tok_) return false;

    // lambda for comparing children
    auto cmpChildren = [](const shared_ptr<Node> childA, const shared_ptr<Node> childB) -> bool {
        if (childA == childB) return true;             // equal pointers
        if (!childA || !childB) return false;          // one pointer is null
        return Node::Deduper::equal(*childA, *childB); // recurse
    };

    // compare children
    // if commutative and first fails check across
    if (cmpChildren(a.l_, b.l_) && cmpChildren(a.r_, b.r_)) return true;
    if (a.tok_.isCommutative() && cmpChildren(a.l_, b.r_) && cmpChildren(a.r_, b.l_)) return true;
    return false;
}

// produces a shared_ptr<Node> via deduplication techniques
shared_ptr<Node> Node::Deduper::makeNode(const Token& tok, shared_ptr<Node> l, shared_ptr<Node> r) {
    // create a temporarny node
    shared_ptr<Node> temp = make_shared<Node>(tok, l, r);
    
    // try to find a match in the table
    auto found = cache_.find(temp);
    if (found != cache_.end()) {
        return *found;
    }
    
    // node not in table, make new one
    // add to cache
    cache_.insert(temp);
    return temp;
}