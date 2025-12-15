#ifndef __PROPOSITION_H
#define __PROPOSITION_H

#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <memory>
#include <stdexcept>
#include <sstream>

#include "node.hpp"

class Proposition {
public:
    /*
     * Structs
     */

    struct TruthTable {
        std::vector<std::string> cols;
        std::vector<std::vector<bool>> rows;

        // helper function for printing
        void print(std::ostream& stream) const;
    };

    /*
     * Constructors
     */

    // no default constructor bc why would you make a empty tree
    // initializes from a given string
    Proposition(const std::string& str);

    /*
     * Accessors
     */

    // returns a copy of the parsed string
    std::string str() const;

    // get the root node for the proposition
    const std::shared_ptr<Node>& root() const;

    // retrieves all symbols in the tree
    const std::vector<Node*>& symbols() const;

    // retrives the value associated with the symbol node
    bool retrieve(Node* node) const;

    // returns a flattened version of the proposition tree
    std::vector<Node*> flatten() const;

    // evaluate the proposition
    // depends on variable assignments
    bool eval() const;

    // generate a truth table for the proposition
    TruthTable table() const;

    /*
     * Mutators
     */

    // assigns a symbol node with a value
    // if not already in the symbol table it is added
    void assign(Node* node, bool value);

    /*
     * Debug
     */

    // special error codes
    class Error;
    class SymbolError; // variable has no associated value
    class SyntaxError; // syntax is incorrect (typically from having extra vars or operators next to each other)
    class EvalError;   // node can not be evaluated

private:
    std::string raw_;
    std::shared_ptr<Node> root_;
    std::vector<Node*> symbols_; // preserves order
    std::unordered_map<Node*, bool> table_; // fast lookups
};

/*
 * Error Codes
 */


// generic proposition error
class Proposition::Error : public std::exception {
public:
    explicit Error() : tok_(), msg_("An error has occurred.") {}

    explicit Error(const std::string& msg) : tok_(), msg_(msg) {}

    explicit Error(const Token& tok, const std::string& msg = "") : tok_(tok), msg_(msg) {}

    const char* what() const noexcept override {
        return msg_.c_str();
    }

    const Token& token() {
        return tok_;
    }

    const std::string& msg() {
        return msg_;
    }

protected:
    Token tok_;
    std::string msg_;
};

// Error representing that a node (typically of type variable)
// is missing its representation in the symbol table
class Proposition::SymbolError : public Proposition::Error {
public:
    explicit SymbolError() : Error("A symbolic error has occurred.") {}

    explicit SymbolError(const std::string& msg) : Error(msg) {}

    explicit SymbolError(const Token& tok, const std::string& msg = "")
        : Error(tok, formatMsg(tok, msg)) {}

private:
    static std::string formatMsg(const Token& tok, const std::string& msg) {
        std::ostringstream oss;

        if (tok.isValid()) {
            oss << " " << tok << " has no representative value.";
        }
        if (!msg.empty()) {
            oss << " " << msg;
        }

        return oss.str();
    }
};

// Error representing that a syntax error has occurred
// some common syntax errors:
// p & & q
// p p & q
// &
class Proposition::SyntaxError : public Proposition::Error {
public:
    explicit SyntaxError() : Error("A syntactic error has occurred.") {}

    explicit SyntaxError(const std::string& msg) : Error(msg) {}

    explicit SyntaxError(const Token& tok, const std::string& msg = "")
        : Error(tok, formatMsg(tok, msg)) {}

private:
    static std::string formatMsg(const Token& tok, const std::string& msg) {
        std::ostringstream oss;
    
        if (tok.isValid()) {
            oss << " " << tok << " has an invalid position.";
        }
        if (!msg.empty()) {
            oss << " " << msg;
        }

        return oss.str();
    }
};

// Error representing a node can not be evaluated in the tree
class Proposition::EvalError : public Proposition::Error {
public:
    explicit EvalError() : Error("A evaluation error has occurred.") {}

    explicit EvalError(const std::string& msg) : Error(msg) {}

    explicit EvalError(const Token& tok, const std::string& msg = "")
        : Error(tok, formatMsg(tok, msg)) {}
 
private:
    static std::string formatMsg(const Token& tok, const std::string& msg) {
        std::ostringstream oss;

        if (tok.isValid()) {
            oss << " " << tok << " can not be evaluated.";
        }
        if (!msg.empty()) {
            oss << " " << msg;
        }

        return oss.str();
    }
};

/*
FUTURE:
disjunctive normal form:
where every variable and its negation is represented once in each conjunction (miniterm)
each minterm appears only once
a bunch of ands combined with ors (x && y) || (~y && x)

if i do this i am going to need a way to compare the propositions
aka i need table()
*/

#endif //__PROPOSITION_H