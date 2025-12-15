#ifndef __PROPOSITION_TOKEN_H
#define __PROPOSITION_TOKEN_H

#include <iostream>
#include <string_view>

class Token {
public:
    // identifiers for different tokens
    enum class Type {
        None,
        Not,
        And,
        Xor,
        Or,
        Implication,
        Biconditional,
        Open,
        Close,
        Variable,
        True,
        False
    };

    // indicates what kind of operation the token performs
    // unary = one parameter
    // binary = two parameters
    enum class Arity {
        None,
        Unary,
        Binary
    };

    // a structure of properties associated with specific token types
    struct Properties {
        std::string_view name = "UNKNOWN";   // standardized name for token
        Arity arity      = Arity::None; // operation type
        int precedence   = 0;           // higher number = higher precedence
        bool commutative = false;       // p & q == q & p
        bool associative = false;       // (p & q) & r == p & (q & r)
    };

    /*
     * Static
     */

    // return a structure of properties
    static Properties properties(Type t);

    /*
     * Constructors
     */

    Token();
    Token(Type t, std::string_view s = std::string_view());

    /*
     * Operators
     */

    // compares two tokens to see if they represent the same thing
    // variables need to have the same lexeme
    bool operator==(const Token& other) const;
    bool operator!=(const Token& other) const;

    /*
     * Mutators
     */

    void set(Type t, std::string_view s = std::string_view());

    /*
     * Accessors
     */

    // returns the tokens type
    Type type() const;

    // returns the lexeme ("raw" string input)
    std::string_view lexeme() const;
    
    // get the associated name of a token
    std::string_view name() const;

    // get the arity of a token
    Arity arity() const;

    // token precedence (0 mean none)
    int precedence() const;

    /*
     * Checks
     */

    bool isNull() const;
    bool isValid() const;
    bool isVar() const;
    bool isParen() const;
    bool isLiteral() const;
    bool isOp() const;

    bool isCommutative() const;
    bool isAssociative() const;

private:
    Type type_;
    std::string_view lexeme_;
};

/*
 * Debug
 */

// debug print
std::ostream& operator<<(std::ostream& os, const Token& tok);

#endif //__PROPOSITION_TOKEN_H