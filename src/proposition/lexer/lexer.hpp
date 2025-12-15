#ifndef __PROPOSITION_LEXER_H
#define __PROPOSITION_LEXER_H

#include <string>
#include <string_view>
#include <vector>
#include <array>

// simply iterator for string_view
// that deliminates a string
class Lexer {
public:

    /*
     * Static 
     */

    // character array of deliminators to consider
    // note whitespace is always considered a deliminator
    static constexpr char DELIMS[] = "()[]{}~";

    // character array of special deliminators for literals
    // the lexer does not apply lexing rules to characters within a literal statement
    // everything is treated as one statement
    static constexpr char LITERALS[] = "\"'";

    static bool isDelim(char c);
    static bool isLiteral(char c);

    /*
     * Constructors
     */

    Lexer();
    Lexer(std::string_view str);

    /*
     * Mutators
     */

    // sets the lexer to parse the given string
    void set(std::string_view str);

    // skips ahead the given number of characters
    void skip(size_t i);

    // lex the current position in the string
    // increment the string to the next thing to parse
    // returns a empty view if there is nothing left
    std::string_view next();

private:
    std::string_view consumeDelim();
    std::string_view consumeLiteral();

    std::string_view view_;  // view of the next characters to lex
};

#endif //__PROPOSITION_LEXER_H