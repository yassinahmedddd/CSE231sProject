// Multiply.h - Student 4
// Matrix multiplication and power.
#ifndef MULTIPLY_H
#define MULTIPLY_H

#include <string>
#include <cfloat>
#include <cmath>
#include "Matrix.h"
using namespace std;

// result = a * b. Returns false if the sizes do not match, or if a value
// is too big for float. result must not be the same variable as a or b.
bool multiply(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getCols() != b.getRows()) return false;

    result.setSize(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < b.getCols(); j++) {
            double re = 0;
            double im = 0;
            for (int k = 0; k < a.getCols(); k++) {
                double ar = a.getRe(i, k), ai = a.getIm(i, k);
                double br = b.getRe(k, j), bi = b.getIm(k, j);
                // (ar + ai i)(br + bi i)
                re += ar * br - ai * bi;
                im += ar * bi + ai * br;
            }
            if (fabs(re) > FLT_MAX || fabs(im) > FLT_MAX) return false;
            result.set(i, j, (float)re, (float)im);
        }
    }
    return true;
}

// Reads the power. It must be a positive integer: digits only, not zero.
bool parsePower(const string& s, long long& x) {
    if (s.length() == 0 || s.length() > 18) return false;

    x = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        x = x * 10 + (s[i] - '0');
    }
    return x > 0;
}

// result = a ^ x, using repeated squaring.
// Example: a^13 = a^8 * a^4 * a^1, so we only need a few multiplications.
bool power(const Matrix& a, long long x, Matrix& result) {
    if (!isSquare(a) || x <= 0) return false;

    Matrix base = a;            // a, a^2, a^4, a^8, ...
    Matrix temp;
    bool started = false;       // false while result is still empty

    while (true) {
        if (x % 2 == 1) {
            if (!started) {
                result = base;
                started = true;
            } else {
                if (!multiply(result, base, temp)) return false;
                result = temp;
            }
        }
        x = x / 2;
        if (x == 0) break;
        if (!multiply(base, base, temp)) return false;
        base = temp;
    }
    return true;
}

#endif
