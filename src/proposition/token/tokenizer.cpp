#include "token.hpp"
#include "tokenizer.hpp"

using namespace std;

/*
 * Static
 */

// parsing tree
const Trie Tokenizer::trie_({
    { // NOT
        {"~", "not"}, 
        Token::Type::Not
    },

    { // AND
        {"&", "&&", "^", "and"}, 
        Token::Type::And
    },

    { // XOR
        {"@", "xor"}, 
        Token::Type::Xor
    },

    { // OR
        {"|", "||", "v", "or"}, 
        Token::Type::Or
    },

    { // IMPLICATION
        {"->", "=>", "implies"}, 
        Token::Type::Implication
    },

    { // BICONDITIONAL
        {"<->", "<=>", "=", "iff"}, 
        Token::Type::Biconditional
    },

    { // OPEN
        {"(", "["}, 
        Token::Type::Open
    },

    { // CLOSE
        {")", "]"}, 
        Token::Type::Close
    },

    { // TRUE
        {"t", "true"},
        Token::Type::True
    },

    { // FALSE
        {"f", "false"},
        Token::Type::False
    }
});

/*
 * Constructors
 */

Tokenizer::Tokenizer() : lexer_() {}
Tokenizer::Tokenizer(string_view str) : lexer_(str) {}

/*
 * Mutators
 */

void Tokenizer::set(string_view str) {
    lexer_.set(str);
}

Token Tokenizer::next() {
    // if no string, then no token
    string_view lexeme = lexer_.next();
    if (lexeme.empty()) {
        return Token();
    }


    // try to match to a token type
    // if no match its a variable
    Token::Type type = trie_.match(lexeme);
    if (type == Token::Type::None) {
        return Token(Token::Type::Variable, lexeme);
    }
    else {
        return Token(type, lexeme);
    }
};