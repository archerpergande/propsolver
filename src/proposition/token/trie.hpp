#ifndef __PROPOSITION_TRIE
#define __PROPOSITION_TRIE

#include <unordered_map>
#include <string>
#include <string_view>
#include <vector>
#include <memory>
#include <utility>

#include "token.hpp"

// Trie for matching strings
// stores standard ascii only
// case does not matter
class Trie {
public:

    // the size of ascii values supported (0-127)
    // standard ascii contains 128 characters
    static constexpr unsigned char ASCII_SIZE = 128;

    // defines a single rule
    struct Rule {
        std::string_view str;
        Token::Type type;

        Rule(std::string_view s, Token::Type t) : str(s), type(t) {}
    };

    // defines a list of similar rules
    struct RuleGroup {
        std::vector<std::string_view> family;
        Token::Type type;

        RuleGroup(std::vector<std::string_view> v, Token::Type t) : family(v), type(t) {}
    };

    // constructors
    Trie();
    Trie(Token::Type t);
    Trie(const std::vector<RuleGroup>& groups); // RuleGroup used to simplify constructor

    // returns the total number of nodes in the tree (not including root)
    size_t size() const;

    // get the type
    const Token::Type& type() const;
    Token::Type& type();

    // returns the next trie node
    // SAME LIFETIME AS PARENT
    Trie* child(unsigned char c) const;

    // returns the next trie node
    // if a node is not present, one is created
    // throws out_of_range if trie can not hold given character
    // SAME LIFETIME AS PARENT
    std::pair<Trie*, bool> emplace(unsigned char c, Token::Type t = Token::Type::None);

    // inserts into the trie
    void insert(unsigned char c, Token::Type t);
    void insert(std::string_view str, Token::Type t);
    void insert(const std::vector<std::string_view>& v, Token::Type t);
    
    // inserts for rule structs
    void insert(const Rule& rule);
    void insert(const RuleGroup& group);
    void insert(const std::vector<RuleGroup>& groups);

    // determines if the current trie is a leaf
    bool leaf() const;

    // removes a string from the trie (memory persists)
    void remove(unsigned char c);
    void remove(std::string_view str);
    void remove(const std::vector<std::string_view>& v);

    // removes a string from the trie + memory
    // returns true if the Trie is now a leaf (empty)
    void erase(unsigned char c);
    void erase(std::string_view str);
    void erase(const std::vector<std::string_view>& v);

    // matches the string given 1 to 1 with the trie
    // returns the id of the match
    Token::Type match(std::string_view str) const;

    // searches the given string (left to right) for the first instance of a match
    // updates *left with parts of the string that were skipped over to find the match
    // returns the token of the match
    Token search(std::string_view str, std::string_view* left = nullptr, std::string_view* right = nullptr) const;

    // debug function to print the trie contents to cout
    void print(const std::string prefix = "") const;

private:
    Token::Type end_; // indicates if the trie node matches a endpoint of a string
    std::unique_ptr<Trie> children_[ASCII_SIZE]; // table can only hold standard ascii values
};

#endif //__PROPOSITION_TRIE