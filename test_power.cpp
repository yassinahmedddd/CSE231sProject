// test_power.cpp - Student 4
// Tests multiply, power and parsePower with sample input.
#include <iostream>
#include <string>
#include "Multiply.h"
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

    parseMatrix("[1 2;3 4]", a);
    parseMatrix("[5 6;7 8]", b);
    check("multiply", "[19 22;43 50]", multiply(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[i 1]", a);
    parseMatrix("[i;2]", b);
    check("multiply complex", "[1]", multiply(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]", a);
    parseMatrix("[3 4.2 10.2;12 -1 0]", b);
    check("multiply with wrong sizes (Example 8)", "ERROR", multiply(a, b, r) ? text(r) : "ERROR");

    parseMatrix("[1 -2.5;4 5.2]", a);
    check("power 2 (Example 2)", "[-9 -15.5;24.8 17.04]", power(a, 2, r) ? text(r) : "ERROR");

    long long x;
    check("power text 13", "ok", parsePower("13", x) ? "ok" : "ERROR");
    check("power text 2.5", "ERROR", parsePower("2.5", x) ? "ok" : "ERROR");
    check("power text -1", "ERROR", parsePower("-1", x) ? "ok" : "ERROR");
    check("power text 0", "ERROR", parsePower("0", x) ? "ok" : "ERROR");
    return 0;
}
