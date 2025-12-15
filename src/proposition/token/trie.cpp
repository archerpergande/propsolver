#include <iostream>
#include <sstream>
#include <stdexcept>
#include "trie.hpp"

using namespace std;

static constexpr unsigned char NULL_CHAR = '\0';

Trie::Trie() : end_(Token::Type::None), children_() {}

Trie::Trie(Token::Type t) : end_(t), children_() {}

Trie::Trie(const vector<RuleGroup>& groups) : Trie() {
    insert(groups);
}

// validates a given character
static unsigned char normalizeChar(unsigned char c) {
    c = tolower(c);
    return (c < Trie::ASCII_SIZE) ? c : NULL_CHAR;
}

size_t Trie::size() const {
    size_t n = 0;
    for (auto i = 0; i < Trie::ASCII_SIZE; i++) {
        if (this->child(i)) {
            n += 1 + this->child(i)->size();
        }
    }

    return n;
}

Token::Type& Trie::type() {
    return end_;
}

const Token::Type& Trie::type() const {
    return end_;
}

Trie* Trie::child(unsigned char c) const {
    c = normalizeChar(c);
    if (c == NULL_CHAR) {
        return nullptr;
    }
    else {
        return children_[c].get();
    }
}

pair<Trie*, bool> Trie::emplace(unsigned char c, Token::Type t) {
    bool created = false;
    c = normalizeChar(c);

    // throw error if character is invalid
    if (c == NULL_CHAR) {
        ostringstream oss;
        oss << "Proposition Trie can only support ASCII (0-" << Trie::ASCII_SIZE - 1 << "). ";
        oss << "Character " << c << " (" << static_cast<unsigned int>(c) << ") was given.";
        throw out_of_range(oss.str());
    }
    // create new node if none exists
    if (children_[c] == nullptr) {
        children_[c] = make_unique<Trie>(t);
        created = true;
    }

    return pair<Trie*, bool>(children_[c].get(), created);
}

void Trie::insert(unsigned char c, Token::Type t) {
    // get a node for the character
    Trie* node = this->emplace(c, t).first;

    // emplace only sets id if a new node is created
    // so we force it here
    node->end_ = t;
}

void Trie::insert(string_view str, Token::Type t) {
    Trie* cur = this;

    for (unsigned char c : str) {
        cur = cur->emplace(c).first;
    }

    cur->end_ = t;
}

// insert the given strings into the trie
void Trie::insert(const vector<string_view>& v, Token::Type t) {
    for (auto& str : v) {
        insert(str, t);
    }
}

void Trie::insert(const Rule& rule) {
    insert(rule.str, rule.type);
}

void Trie::insert(const RuleGroup& group) {
    insert(group.family, group.type);
}

void Trie::insert(const vector<RuleGroup>& groups) {
    for (auto& group : groups) {
        insert(group);
    }
}

// check if the root trie is a leaf
bool Trie::leaf() const {
    for (auto& child : children_) {
        if (child != nullptr) {
            return false;
        }
    }

    return true;
}

void Trie::remove(unsigned char c) {
    Trie* next = this->child(c);
    next->end_ = Token::Type::None;
}

// removes the string but doe not delete the memory
void Trie::remove(string_view str) {
    Trie* cur = this;

    for (unsigned char c : str) {
        cur = cur->child(c);

        // string not in trie return early
        if (!cur) {
            return;
        }
    }

    cur->end_ = Token::Type::None;
}

void Trie::remove(const vector<string_view>& v) {
    for (auto& str : v) {
        remove(str);
    }
}

void Trie::erase(unsigned char c) {
    // check c is within range and exists in children
    c = normalizeChar(c);
    if (c != NULL_CHAR && children_[c]) {
        children_[c].reset();
    }
}

// helper to recursively delete nodes
static bool eraseRecurse(Trie* root, string_view str) {
    // no root, nothing to do
    if (!root) {
        return false;
    }
    // no characters left, nothing to do
    else if (str.empty()) {
        if (root->type() == Token::Type::None) {
            return false;
        }

        root->type() = Token::Type::None;
        return root->leaf();
    }

    // check character is valid
    unsigned char c = normalizeChar(str[0]);
    if (c == NULL_CHAR) {
        return false;
    }

    // recurse to child
    // if child is empty erase it
    Trie* child = root->child(c);
    bool childEmpty = eraseRecurse(child, str.substr(1));
    if (childEmpty) {
        root->erase(c);
    }

    // return if root is now empty
    return root->leaf();
}

void Trie::erase(string_view str) {
    eraseRecurse(this, str);
}

// removes the given strings from the trie and associated memory
// returns true if the given trie is now a leaf (empty)
void Trie::erase(const vector<string_view>& v) {
    for (auto& str : v) {
        erase(str);
    }
}

// match a given string 1 to 1 with the trie
// returns the associated token id
Token::Type Trie::match(string_view str) const {
    const Trie* cur = this;

    for (unsigned char c : str) {
        cur = cur->child(c);
        if (cur == nullptr) {
            return Token::Type::None;
        }
    }

    return cur->end_;
}

Token Trie::search(string_view str, string_view* left, string_view* right) const {
    Token::Type t;
    string_view curView;
    size_t i = 0, j;

    // double sliding window
    while (i < str.size()) {
        j = str.size();

        // reverse sliding window to match longest strings first
        while (j > i) {
            curView = str.substr(i, j - i);
            t = match(curView);
            
            if (t != Token::Type::None) {
                if (left) {
                    *left = str.substr(0, i);
                }
                if (right) {
                    *right = str.substr(j);
                }
                return Token(t, curView);
            }

            j--;
        }

        i++;
    }

    return Token();
}

// debug print
void Trie::print(const string prefix) const {
    const Trie* cur = this;

    // print if the is the end of the string
    if (end_ != Token::Type::None) {
        cout << static_cast<int>(end_) << " " <<  prefix << endl;
    }
    
    // recurse to all children
    for (auto i = 0; i < Trie::ASCII_SIZE; i++) {
        if (cur->child(i)) {
            cur->child(i)->print(prefix + static_cast<char>(i));
        }
    }
}