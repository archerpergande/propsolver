#include <iostream>

#include "linenoise-ng/linenoise.h"
#include "proposition/proposition.hpp"

using namespace std;

// runtime if no expressions were given as command line arguments
void runtimeLoop() {
    char *input;

    // introduction message
    cout << "|============================|" << endl;
    cout << "| Propositional Logic Solver |" << endl;
    cout << "|============================|" << endl << endl;

    // get first input
    input = linenoise("Enter an expression (or nothing to quit): ");

    // loop
    while (input != nullptr && input[0] != '\0') {
        // genereate proposition and solve
        Proposition prop(input);
        Proposition::TruthTable table = prop.table();
        table.print(cout);
        cout << endl;

        // prompt again
        free(input);
        input = linenoise("Enter an expression (or nothing to quit): ");
    }

    // final free if necessary
    if (input) {
        free(input);
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        for (size_t i = 1; i < argc; i++) {
            Proposition prop(argv[i]);
            Proposition::TruthTable table = prop.table();
            table.print(cout);
            cout << endl;
        }
    }
    else {
        runtimeLoop();
    }
    return 0;
}