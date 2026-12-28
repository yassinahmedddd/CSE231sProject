// main.cpp - Student 2
// Reads a matrix, an operator and (if needed) a second input,
// then prints the result or ERROR.
#include <iostream>
#include <string>
#include "Matrix.h"
#include "Parser.h"
#include "Printer.h"
#include "Multiply.h"
#include "Determinant.h"
#include "Inverse.h"
using namespace std;

// Reads one line and removes spaces at its end (and \r from Windows files).
string readLine() {
    string s;
    getline(cin, s);
    while (s.length() > 0 && (s[s.length() - 1] == ' '
                           || s[s.length() - 1] == '\r')) {
        s.erase(s.length() - 1);
    }
    return s;
}

int printError() {
    cout << "ERROR" << endl;
    return 0;
}

int main() {
    Matrix a, b, result;

    if (!parseMatrix(readLine(), a)) return printError();

    string line = readLine();
    if (line.length() != 1) return printError();
    char op = line[0];

    bool ok = false;
    if (op == '+' || op == '-' || op == '*' || op == '/') {
        if (!parseMatrix(readLine(), b)) return printError();
        if (op == '+') ok = add(a, b, result);
        if (op == '-') ok = subtract(a, b, result);
        if (op == '*') ok = multiply(a, b, result);
        if (op == '/') ok = divide(a, b, result);
    } else if (op == '^') {
        long long x;
        ok = isSquare(a) && parsePower(readLine(), x) && power(a, x, result);
    } else if (op == 'T') {
        transpose(a, result);
        ok = true;
    } else if (op == 'I') {
        ok = inverse(a, result);
    } else if (op == 'D') {
        Complex det;
        if (!determinant(a, det)) return printError();
        cout << formatComplex(det.re, det.im) << endl;
        return 0;
    }

    if (!ok) return printError();
    printMatrix(result);
    return 0;
}
