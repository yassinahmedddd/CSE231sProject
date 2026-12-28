// test_basic.cpp - Student 3
// Tests add, subtract and transpose with sample input.
#include <iostream>
#include <string>
#include "Matrix.h"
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

int main() {
    Matrix a, b, r;

    parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]", a);
    parseMatrix("[3 4.2 10.2;12 -1 0;67 2 13]", b);
    check("add (Example 1)", "[4 1.7 13.2;16 4.25 6;74 10 22.12]", add(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[5+i 2;3 4]", a);
    parseMatrix("[1 2;3 4-2i]", b);
    check("subtract complex", "[4+i 0;0 2i]", subtract(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[1 2]", a);
    parseMatrix("[1;2]", b);
    check("add with different sizes", "ERROR", add(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[1 -2.5;4 5.2]", a);
    transpose(a, r);
    check("transpose (Example 3)", "[1 4;-2.5 5.2]", text(r));
    return 0;
}
