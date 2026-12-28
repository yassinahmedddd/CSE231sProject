// test_det.cpp - Student 5
// Tests determinant with sample input.
#include <iostream>
#include <string>
#include "Determinant.h"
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

string det(string input) {
    Matrix m;
    Complex d;
    parseMatrix(input, m);
    return determinant(m, d) ? formatComplex(d.re, d.im) : "ERROR";
}

int main() {
    check("2x2 (Example 4)", "15.2", det("[1 -2.5;4 5.2]"));
    check("3x3 that needs a row swap", "-2", det("[0 1 2;1 0 3;4 -3 8]"));
    check("complex", "-7", det("[i 2;3 i]"));
    check("zero determinant", "0", det("[1 2;2 4]"));
    check("not square (Example 7)", "ERROR", det("[1 -2.5 10;4 5.2 12]"));
    return 0;
}
