// Parser.h - Student 1
// Converts the input string, for example [1 2;3+4i 5], to a Matrix.
#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <cstdlib>
#include <cfloat>
#include "Matrix.h"
using namespace std;

// Reads digits with at most one decimal point, starting at s[pos].
// Moves pos to the first character after the number.
// Returns false if there are no digits or the number is too big for float.
bool parseNumber(const string& s, int& pos, float& value) {
    string number = "";
    int digits = 0;
    int points = 0;

    while (pos < (int)s.length()) {
        char c = s[pos];
        if (c >= '0' && c <= '9') digits++;
        else if (c == '.' && points == 0) points++;
        else break;
        number += c;
        pos++;
    }
    if (digits == 0) return false;

    double d = atof(number.c_str());
    if (d > FLT_MAX) return false;
    value = (float)d;
    return true;
}

// Reads one matrix element: 5   -2.5   3i   -i   1+2i   4-0.5i
// An element is one part, or a real part followed by an imaginary part.
bool parseElement(const string& s, int& pos, float& re, float& im) {
    re = 0;
    im = 0;

    for (int part = 1; part <= 2; part++) {
        float sign = 1;
        if (pos < (int)s.length() && (s[pos] == '+' || s[pos] == '-')) {
            if (s[pos] == '-') sign = -1;
            pos++;
        }

        // "i" alone means 1i
        float value = 1;
        bool onlyI = pos < (int)s.length() && s[pos] == 'i';
        if (!onlyI && !parseNumber(s, pos, value)) return false;

        if (pos < (int)s.length() && s[pos] == 'i') {
            im = sign * value;
            pos++;
            return true;            // the imaginary part is always the last
        }
        if (part == 2) return false;    // for example 1+2 without i
        re = sign * value;

        bool hasSecondPart = pos < (int)s.length()
                             && (s[pos] == '+' || s[pos] == '-');
        if (!hasSecondPart) return true;
    }
    return false;
}

// Reads the full matrix. Returns false for any missing or unexpected input.
bool parseMatrix(const string& s, Matrix& m) {
    int length = s.length();
    if (length < 3 || s[0] != '[') return false;

    static float re[MAX_SIZE][MAX_SIZE];
    static float im[MAX_SIZE][MAX_SIZE];
    int row = 0;
    int col = 0;
    int cols = 0;
    int pos = 1;

    while (true) {
        if (row == MAX_SIZE || col == MAX_SIZE) return false;
        if (!parseElement(s, pos, re[row][col], im[row][col])) return false;
        col++;

        if (pos >= length) return false;    // the ] is missing
        char c = s[pos];
        pos++;

        if (c == ' ') continue;             // next element in the same row
        if (c != ';' && c != ']') return false;

        // The row is finished: all the rows must have the same length.
        if (row == 0) cols = col;
        if (col != cols) return false;
        row++;
        col = 0;
        if (c == ']') break;
    }
    if (pos != length) return false;        // extra characters after ]

    m.setSize(row, cols);
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < cols; j++) {
            m.set(i, j, re[i][j], im[i][j]);
        }
    }
    return true;
}

#endif
