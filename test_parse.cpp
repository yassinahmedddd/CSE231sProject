// test_parse.cpp - Student 1
// Tests parseMatrix with sample input.
#include <iostream>
#include <string>
#include "Parser.h"
#include "Printer.h"
using namespace std;

void check(string name, string expected, string actual) {
    cout << name << endl;
    cout << "  Expected: " << expected << endl;
    cout << "  Actual:   " << actual << endl;
    if (expected == actual) cout << "  PASS" << endl;
    else cout << "  FAIL" << endl;
}

// Converts a matrix to a string so we can compare it.
string text(const Matrix& m) {
    string s = "[";
    for (int i = 0; i < m.getRows(); i++) {
        if (i > 0) s += ";";
        for (int j = 0; j < m.getCols(); j++) {
            if (j > 0) s += " ";
            s += formatComplex(m.getRe(i, j), m.getIm(i, j));
        }
    }
    return s + "]";
}

string parse(string input) {
    Matrix m;
    return parseMatrix(input, m) ? text(m) : "ERROR";
}

int main() {
    check("normal matrix", "[10 2.13 3;-5 0 4;16.5 1 8]", parse("[10 2.13 3;-5 0 4;16.5 1 8]"));
    check("complex values", "[1+2i -i;3.5i 4-0.5i]", parse("[1+2i -i;3.5i 4-0.5i]"));
    check("rows with different lengths", "ERROR", parse("[1 -2.5 10;4 5.2]"));
    check("missing bracket", "ERROR", parse("[1 2;3 4"));
    check("unexpected letter", "ERROR", parse("[1 x;3 4]"));
    check("missing value", "ERROR", parse("[1 2;3 ]"));
    return 0;
}
