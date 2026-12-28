// test_print.cpp - Student 2
// Tests formatNumber, formatComplex and printMatrix with sample input.
#include <iostream>
#include <string>
#include "Printer.h"
using namespace std;

void check(string name, string expected, string actual) {
    cout << name << endl;
    cout << "  Expected: " << expected << endl;
    cout << "  Actual:   " << actual << endl;
    if (expected == actual) cout << "  PASS" << endl;
    else cout << "  FAIL" << endl;
}

int main() {
    check("at most 4 decimals", "0.3421", formatNumber(0.342105));
    check("no extra zeros", "13.2", formatNumber(13.20));
    check("integer", "-5", formatNumber(-5));
    check("no negative zero", "0", formatNumber(-0.00001));
    check("complex", "1-2.5i", formatComplex(1, -2.5));
    check("imaginary only", "i", formatComplex(0, 1));

    Matrix m;
    m.setSize(2, 2);
    m.set(0, 0, 1, 0);
    m.set(0, 1, -2.5, 0);
    m.set(1, 0, 4, 2);
    m.set(1, 1, 5.2, 0);
    cout << "printMatrix, expected [1 -2.5;4+2i 5.2]" << endl;
    printMatrix(m);
    return 0;
}
