#ifndef __PROPOSITION_TOKENIZER_H
#define __PROPOSITION_TOKENIZER_H

#include <string_view>

#include "../lexer/lexer.hpp"
#include "token.hpp"
#include "trie.hpp"

// converts text into propositional tokens
class Tokenizer {
public:
    /*
     * Constructors
     */

    Tokenizer();
    Tokenizer(std::string_view str);

    /*
     * Mutators
     */

    void set(std::string_view str);

    Token next();

private:
    Lexer lexer_; // internal lexing
    static const Trie trie_; // converts text to tokens
};

#endif //__PROPOSITION_TOKENIZER_H