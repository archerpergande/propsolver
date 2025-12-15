#include <iostream>
#include <cctype>

#include "lexer.hpp"

using namespace std;

/* 
 * Static
 */

// checks if the given character is a lexer deliminator
bool Lexer::isDelim(char c) {
    // whitespace are always delims
    if (isspace(c)) {
        return true;
    }

    // check for lexer specific delims
    for (char delim : DELIMS) {
        if (c == delim) {
            return true;
        }
    }

    return false;
}

// checks if the given character is a lexer literal
bool Lexer::isLiteral(char c) {
    for (char literal : LITERALS) {
        if (c == literal) {
            return true;
        }
    }

    return false;
}

/* 
 * Helpers
 */

// returns the index of the next found deliminator
// if no deliminator is found string_view::npos is returned
static size_t findDelim(string_view str, size_t pos = 0) {
    while (pos < str.size() && !Lexer::isDelim(str[pos])) pos++;
    
    if (pos < str.size()) {
        return pos;
    }
    else {
        return string_view::npos;
    }
}

/* 
 * Constructors
 */

Lexer::Lexer() : view_() {}

Lexer::Lexer(string_view str) : view_(str) {}

/*
 * Mutators
 */

void Lexer::set(string_view str) {
    view_ = str;
}

void Lexer::skip(size_t i) {
    view_.remove_prefix(i);
}

// helper assumes view_ is indexed to valid character
string_view Lexer::consumeDelim() {
    string_view lexeme;
    size_t end = findDelim(view_);

    // starting position is a delim
    if (end == 0 && !isspace(view_[0])) {
        lexeme = view_.substr(0, 1);
        view_.remove_prefix(1);
    }
    // starting position is not a delim
    // get everything to it and treat it as a word
    else {
        lexeme = view_.substr(0, end);
        view_.remove_prefix(end);
    }

    return lexeme;
}

// helper assumes view_ is indexed to a valid literal
string_view Lexer::consumeLiteral() {
    size_t pos = 1;
    string_view lexeme;

    // find ending literal
    // must match the starting one: " ", not " '
    while (pos < view_.size() && view_[pos] != view_[0]) pos++;

    // get the lexeme (+1 to including closing literal)
    pos = (pos < view_.size()) ? pos + 1 : pos;
    lexeme = view_.substr(0, pos);
    view_.remove_prefix(pos);

    return lexeme;
}

string_view Lexer::next() {
    // skip all whitespace
    while (!view_.empty() && isspace(view_.front())) {
        view_.remove_prefix(1);
    }
    // nothing in view
    if (view_.empty()) {
        return string_view();
    }

    // literal lexing
    if (isLiteral(view_.front())) {
        return consumeLiteral();
    }
    // deliminator lexer
    else {
        return consumeDelim();
    }
}