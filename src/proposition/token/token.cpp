#include <iostream>
#include <sstream>
#include <unordered_map>
#include <cctype>

#include "token.hpp"

using namespace std;

/*
 * Static
 */

// holds all the metadata for each token type
Token::Properties Token::properties(Token::Type t) {
    switch (t) {
        case Type::Not:
            return {"NOT", Arity::Unary, 6, false, false};
        case Type::And:
            return {"AND", Arity::Binary, 5, true, true};
        case Type::Xor:
            return {"XOR", Arity::Binary, 4, true, true};
        case Type::Or:
            return {"OR", Arity::Binary, 3, true, true};
        case Type::Implication:
            return {"IMPL", Arity::Binary, 2, false, false};
        case Type::Biconditional:
            return {"BI", Arity::Binary, 1, true, false};
        case Type::Open:
            return {"OPEN"};
        case Type::Close:
            return {"CLOSE"};
        case Type::Variable:
            return {"VAR"};
        case Type::True:
            return {"TRUE"};
        case Type::False:
            return {"FALSE"};
        default:
            return {};
    }
}

/*
 * Constructors
 */

Token::Token() : type_(Type::None), lexeme_() {}

Token::Token(Type t, string_view s) : type_(t), lexeme_(s) {}

/*
 * Operators
 */

bool Token::operator==(const Token& other) const {
    // match types
    if (type_ == other.type_) {
        // if variable type compare lexemes
        if (type_ == Type::Variable) {
            return (this->lexeme_ == other.lexeme_);
        }
        // else they are equal
        else {
            return true;
        }
    }

    // types dont match
    return false;
}

bool Token::operator!=(const Token& other) const {
    return !(*this == other);
}

/*
 * Mutators
 */

void Token::set(Type t, string_view s) {
    type_ = t;
    lexeme_ = s;
}

/*
 * Accessors
 */

Token::Type Token::type() const {
    return type_;
}

string_view Token::lexeme() const {
    return lexeme_;
}

string_view Token::name() const {
    return properties(type_).name;
}

Token::Arity Token::arity() const {
    return properties(type_).arity;
}

int Token::precedence() const {
    return properties(type_).precedence;
}

/*
 * Checks
 */

bool Token::isNull() const {
    // variables must have a lexeme
    if (type_ == Type::Variable) {
        return lexeme_.empty();
    }
    // everything else is negligible
    else {
        return (type_ == Type::None);
    }
}

bool Token::isValid() const {
    return !isNull();
}

bool Token::isVar() const {
    return (type_ == Type::Variable);
}

bool Token::isParen() const {
    return (type_ == Type::Open || type_ == Type::Close);
}

bool Token::isLiteral() const {
    return (type_ == Type::True || type_ == Type::False);
}

bool Token::isOp() const {
    return (properties(type_).arity != Arity::None);
}

bool Token::isCommutative() const {
    return properties(type_).commutative;
}

bool Token::isAssociative() const {
    return properties(type_).associative;
}

/*
 * Debug
 */

// debug print
// "lexeme"(TYPE:ID)
ostream& operator<<(ostream& os, const Token& tok) {
    // convert type to numerical value
    int t = static_cast<int>(tok.type());

    // print the token view
    os << "\"" << tok.lexeme() << "\"";

    // print name + type
    os << "(" << tok.name() << ":" << t << ")";
    
    return os;
}