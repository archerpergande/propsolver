#include <iostream>
#include <stack>
#include <iomanip>

#include "token/token.hpp"
#include "token/tokenizer.hpp"

#include "node.hpp"
#include "proposition.hpp"

using namespace std;

/*
 * Static
 */

static void reduceStack(Node::Deduper& deduper, stack<Token>& ops, stack<shared_ptr<Node>>& tree) {
    // check there is something to reduce
    // BUG: if this function is called that means we should be reducing
    // something HAS to happen
    if (ops.empty()) {
        throw Proposition::SyntaxError("Undefined error.");
    }
    else if (ops.top().arity() == Token::Arity::None) {
        throw Proposition::SyntaxError(ops.top());
    }
    
    shared_ptr<Node> r = nullptr;
    shared_ptr<Node> l = nullptr;
    Token tok;
    size_t hash;

    // get base
    // BUG: top has to be an operator type
    tok = ops.top();
    ops.pop();

    // get right
    // BUG: binary operator has no children
    if (!tree.empty()) {
        r = tree.top();
        tree.pop();
    }

    // get left (if applicable)
    // BUG: binary operator has one child
    if (tok.arity() == Token::Arity::Binary && !tree.empty()) {
        l = tree.top();
        tree.pop();
    }

    // check valid number of children exist
    if (tok.arity() == Token::Arity::Unary && !r) {
        throw Proposition::SyntaxError(tok, "Unary operator has nothing to operate on.");
    }
    else if (tok.arity() == Token::Arity::Binary && (!l || !r)) {
        throw Proposition::SyntaxError(tok, "Binary operator missing operand(s).");
    }
    
    tree.push(deduper.makeNode(tok, l, r));
}

static bool evalSolve(Node* node, bool left, bool right) {
    switch (node->token().type()) {
        case Token::Type::And:
            return (left && right);
        case Token::Type::Xor:
            return (left ^ right);
        case Token::Type::Or:
            return (left || right);
        case Token::Type::Implication:
            return ((!left) || right);
        case Token::Type::Biconditional:
            return (left == right);
        default:
            throw Proposition::EvalError(node->token());
    }
}

static bool evalDfs(Node* cur, unordered_map<Node*, bool>& memo, const unordered_map<Node*, bool>& table) {
    switch(cur->token().type()) {
        // true means true
        case Token::Type::True:
            return true;

        // false means false
        case Token::Type::False:
            return false;

        // variable lookup in symbol table
        case Token::Type::Variable: 
            if (auto it = table.find(cur); it != table.end()) {
                return it->second;
            }
            else {
                throw Proposition::SyntaxError(cur->token());
            }

        // not is the only unary token type
        // not only has right child
        // try and look up in memoization
        case Token::Type::Not: {
            // nothing to evaluate
            if (!cur->right()) {
                throw Proposition::SyntaxError(cur->token(), "Missing child to evaluate.");
            }
            // cached result
            else if (auto it = memo.find(cur); it != memo.end()) {
                return it->second;
            
            }
            // no cached result, eval and store
            else {
                return !evalDfs(cur->right().get(), memo, table);
            }
        }

        // all other types are binary
        // check for memoization or evaluate directly
        default: {
            // missing something to evaluate
            if (!cur->left() || !cur->right()) {
                throw Proposition::SyntaxError(cur->token(), "Missing child(ren) to evaluate.");
            }
            // cached result
            else if (auto it = memo.find(cur); it != memo.end()) {
                return it->second;
            }
            // no cached result, eval and store
            else {
                bool result = evalSolve(
                    cur,
                    evalDfs(cur->left().get(), memo, table),
                    evalDfs(cur->right().get(), memo, table)
                );

                memo[cur] = result;
                return result;
            }
        }
    }
}

static void flattenDfs(Node* cur, vector<Node*>& flat, unordered_set<Node*>& seen) {
    if (!cur || seen.count(cur) || !cur->token().isOp()) return;
    seen.insert(cur);

    flattenDfs(cur->left().get(), flat, seen);
    flattenDfs(cur->right().get(), flat, seen);

    flat.push_back(cur);
}

/*
 * Constructors
 */

// shunting yard adaptation to build expression trees rather than postfix
// add extra space around beginning and end of input string to helper parser split correctly
Proposition::Proposition(const string& str) : raw_(" " + str + " "), root_(nullptr) {
    stack<shared_ptr<Node>> tree;
    stack<Token> ops;
    size_t seenOperand = 0;

    Node::Deduper deduper;
    Tokenizer tokenizer(raw_);
    Token tok = tokenizer.next();

    while (tok.isValid()) {
        // always force variables into tree nodes
        if (tok.isVar()) {
            tree.push(deduper.makeNode(tok));
            assign(tree.top().get(), false);
            seenOperand++;
        }
        // also force booleans to tree nodes
        // these do not get added to the symbol table though
        else if (tok.isLiteral()) {
            tree.push(deduper.makeNode(tok));
            seenOperand++;
        }
        // push open paren to operator stack
        // parenthesis is not maintained in final tree
        else if (tok.type() == Token::Type::Open) {
            ops.push(tok);
        }
        // close means end the current precedence queue
        // pop out everything into tree nodes
        else if (tok.type() == Token::Type::Close) {
            // BUG
            // technically there can be nothing in some parethesis and it will be ignored
            // but there definitely should be a check for the opening token before popping
            // if ops is empty throw error
            while (!ops.empty() && ops.top().type() != Token::Type::Open) {
                reduceStack(deduper, ops, tree);
            }

            if (ops.empty()) {
                throw SyntaxError(tok, "No opening parenthesis found.");
            }
            else {
                ops.pop();
            }
        }
        // assume we have an operator by this point
        // pop out all the higher precedence as nodes
        else if (tok.isOp()) {
            // BUG
            // we dont actually have an operator?
            // need to test for this one
            if (tok.arity() == Token::Arity::Binary) {
                if (seenOperand == 0) {
                    throw SyntaxError(tok, "Binary operator missing operand(s).");
                }
                else if (seenOperand > 1) {
                    throw SyntaxError(tok, "Binary operator has too many operands.");
                }
                else {
                    seenOperand = 0;
                }
            }

            while (!ops.empty() && tok.precedence() < ops.top().precedence()) {
                reduceStack(deduper, ops, tree);
            }

            ops.push(tok);
            if (tok.arity() == Token::Arity::None) {
                cout << "BUG: TOKEN IS NOT AN OPERATOR" << endl;
            }
        }
        // not anything that can be evaluated
        else {
            throw SyntaxError(tok, "Unknown token.");
        }

        // get next token
        tok = tokenizer.next();
    }

    // reduce all the leftovers in the stack
    while (!ops.empty()) {
        reduceStack(deduper, ops, tree);
    }

    // set the root
    // BUG: tree size > 1 is invalid
    if (!tree.empty()) {
        root_ = tree.top();
    }
    if (tree.size() > 1) {
        cout << "BUG: TREE IS TOO BIG" << endl;
    }
}

/*
 * Accessors
 */

string Proposition::str() const {
    return raw_;
}

const shared_ptr<Node>& Proposition::root() const {
    return root_;
}

const std::vector<Node*>& Proposition::symbols() const {
    return symbols_;
}

bool Proposition::retrieve(Node* node) const {
    return table_.at(node);
}

vector<Node*> Proposition::flatten() const {
    // dfs only adds operator nodes to vector
    // manually add all variables first
    vector<Node*> flat = symbols_;
    unordered_set<Node*> seen;
    
    // modifies the flat vector and adds all ops
    flattenDfs(root_.get(), flat, seen);
    return flat;
}

bool Proposition::eval() const {
    unordered_map<Node*, bool> memo;
    return evalDfs(root_.get(), memo, table_);
}

// Proposition::TruthTable Proposition::table() const {
//     // make flattened vector of necessary nodes
//     // that is the cols

//     // iterate for every combination
//     // iterate over each thing in the vector
//     // computer the values to store in a row
//     // add it to the table
// }

Proposition::TruthTable Proposition::table() const {
    TruthTable truthTable;
    unordered_map<Node*, bool> memo;
    unordered_map<Node*, bool> tableCpy = table_; // cpy table to not disrupt user settings
    vector<Node*> flat = flatten();

    // add strings
    for (auto node : flat) {
        truthTable.cols.push_back(node->str());
        tableCpy[node] = true;
    }

    // evaluations
    size_t n = 1 << symbols_.size();
    for (size_t i = 0; i < n; i++) {
        // set table variables
        for (size_t j = symbols_.size(); j-- > 0;) {
            tableCpy[symbols_[j]] = !((i >> (symbols_.size() - 1 - j)) & 1);
        }

        // calculate values
        // reset memo for dfs
        memo.clear();
        vector<bool> row;
        for (auto node : flat) {
            row.push_back(evalDfs(node, memo, tableCpy));
        }
        truthTable.rows.push_back(move(row));
    }

    return truthTable;
}

/*
 * Mutators
 */

// sets the value of a symbol
// creates a new input if a new node is given
void Proposition::assign(Node* node, bool value) {
    if (table_.find(node) == table_.end()) {
        symbols_.push_back(node);
    }

    table_[node] = value;
}

/*
 * Truth Table
 */

void Proposition::TruthTable::print(ostream& stream) const {
    size_t width, pad, left, right;
    
    // nothing to print
    if (cols.empty() || rows.empty()) {
        stream << "| EMPTY TRUTH TABLE |" << endl;
        return;
    }

    // determine spacer width
    width = 0; // initial |
    for (auto& col : cols) {
        width += col.size() + 3;
    }
    width--; // for initial '|'

    // output headings
    stream << "|" << string(width, '-') << "|" << endl;
    stream << "| ";
    for (auto& col : cols) {
        stream << col << " | ";
    }
    stream << endl;

    // output booleans
    stream << "|" << string(width, '-') << "|" << endl;
    for (size_t i = 0; i < rows.size(); i++) {
        stream << "| ";
        for (size_t j = 0; j < rows[i].size(); j++) {
            pad = cols[j].size();
            left = pad / 2;
            right = pad - left;

            // center the boolean values
            stream << string(left, ' ') << rows[i][j] << string(right, ' ');
            stream << "| ";
        }
        stream << endl;
    }

    stream << "|" << string(width, '-') << "|" << endl;
}