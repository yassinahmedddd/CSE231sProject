// test_inverse.cpp - Student 6
// Tests inverse and divide with sample input.
#include <iostream>
#include <string>
#include "Inverse.h"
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

    parseMatrix("[1 -2.5;4 5.2]", a);
    check("inverse (Example 5)", "[0.3421 0.1645;-0.2632 0.0658]", inverse(a, r) ? text(r) : "ERROR");

    parseMatrix("[2i 0;0 1+i]", a);
    check("inverse complex", "[-0.5i 0;0 0.5-0.5i]", inverse(a, r) ? text(r) : "ERROR");

    parseMatrix("[1 2;2 4]", a);
    check("no inverse", "ERROR", inverse(a, r) ? text(r) : "ERROR");

    parseMatrix("[19 22;43 50]", a);
    parseMatrix("[5 6;7 8]", b);
    check("divide", "[1 2;3 4]", divide(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[1 2]", a);
    parseMatrix("[1 2;3 4;5 6]", b);
    check("divide by a non square matrix", "ERROR", divide(a, b, r) ? text(r) : "ERROR");

    return 0;
}
