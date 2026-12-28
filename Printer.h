// Printer.h - Student 2
// Converts numbers and matrices to the output format.
#ifndef PRINTER_H
#define PRINTER_H

#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <cmath>
#include "Matrix.h"
using namespace std;

// Converts a number to a string with at most 4 decimal places and no
// extra zeros: 0.342105 -> 0.3421   13.20 -> 13.2   5.0 -> 5
string formatNumber(double value) {
    double size = fabs(value);
    ostringstream ss;

    // Extremely big values are printed like 1.5e+20
    if (size >= 1e15) {
        ss << setprecision(7) << value;
        return ss.str();
    }

    // A float is correct to about 7 digits only, so a number with many
    // digits before the point gets fewer digits after it.
    int decimals = 4;
    for (double limit = 1000; decimals > 0 && size >= limit; limit *= 10) {
        decimals--;
    }

    ss << fixed << setprecision(decimals) << value;
    string s = ss.str();

    if (decimals > 0) {
        while (s[s.length() - 1] == '0') s.erase(s.length() - 1);
        if (s[s.length() - 1] == '.') s.erase(s.length() - 1);
    }
    if (s == "-0") s = "0";
    return s;
}

// Converts a complex number to a string: 5   3i   -i   1+2i   4-0.5i
string formatComplex(double re, double im) {
    string r = formatNumber(re);
    string i = formatNumber(im);

    if (i == "0") return r;
    if (i == "1") i = "";
    if (i == "-1") i = "-";

    if (r == "0") return i + "i";
    if (im > 0) return r + "+" + i + "i";
    return r + i + "i";
}

void printMatrix(const Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.getRows(); i++) {
        if (i > 0) cout << ";";
        for (int j = 0; j < m.getCols(); j++) {
            if (j > 0) cout << " ";
            cout << formatComplex(m.getRe(i, j), m.getIm(i, j));
        }
    }
    cout << "]" << endl;
}

#endif
