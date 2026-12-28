// Inverse.h - Student 6
// Matrix inverse (Gauss-Jordan) and division.
#ifndef INVERSE_H
#define INVERSE_H

#include <cfloat>
#include <cmath>
#include "Matrix.h"
#include "Multiply.h"
#include "Determinant.h"
using namespace std;

// Write [A | I], then use row operations until the left side becomes I.
// The right side is then the inverse.
// Returns false if a is not square or has no inverse.
bool inverse(const Matrix& a, Matrix& result) {
    if (!isSquare(a)) return false;

    int n = a.getRows();
    static Complex w[MAX_SIZE][2 * MAX_SIZE];

    // Build [A | I] and divide every row by its biggest value, so that
    // rows with very big or very small numbers are treated the same.
    for (int i = 0; i < n; i++) {
        double biggest = 0;
        for (int j = 0; j < n; j++) {
            w[i][j].re = a.getRe(i, j);
            w[i][j].im = a.getIm(i, j);
            w[i][j + n].re = (i == j) ? 1 : 0;
            w[i][j + n].im = 0;
            if (sizeOf(w[i][j]) > biggest) biggest = sizeOf(w[i][j]);
        }
        if (biggest == 0) return false;     // a row of zeros: no inverse
        for (int j = 0; j < 2 * n; j++) {
            w[i][j].re /= biggest;
            w[i][j].im /= biggest;
        }
    }

    // The biggest value of each column before we start.
    double colSize[MAX_SIZE];
    for (int j = 0; j < n; j++) {
        colSize[j] = 0;
        for (int i = 0; i < n; i++) {
            if (sizeOf(w[i][j]) > colSize[j]) colSize[j] = sizeOf(w[i][j]);
        }
    }

    for (int col = 0; col < n; col++) {
        int pivot = col;
        for (int i = col + 1; i < n; i++) {
            if (sizeOf(w[i][col]) > sizeOf(w[pivot][col])) pivot = i;
        }
        // A pivot that is almost zero is only float rounding error,
        // so the determinant is really zero and there is no inverse.
        if (sizeOf(w[pivot][col]) <= 1e-6 * colSize[col]) return false;

        if (pivot != col) {
            for (int j = 0; j < 2 * n; j++) {
                Complex t = w[col][j];
                w[col][j] = w[pivot][j];
                w[pivot][j] = t;
            }
        }

        // Divide the pivot row by the pivot, so the diagonal becomes 1.
        Complex p = w[col][col];
        for (int j = 0; j < 2 * n; j++) {
            w[col][j] = divideComplex(w[col][j], p);
        }

        // Make the other values of the column zero.
        for (int i = 0; i < n; i++) {
            if (i == col) continue;
            Complex factor = w[i][col];
            for (int j = 0; j < 2 * n; j++) {
                Complex q = multiplyComplex(factor, w[col][j]);
                w[i][j].re -= q.re;
                w[i][j].im -= q.im;
            }
        }
    }

    result.setSize(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Complex v = w[i][j + n];
            if (fabs(v.re) > FLT_MAX || fabs(v.im) > FLT_MAX) return false;
            result.set(i, j, (float)v.re, (float)v.im);
        }
    }
    return true;
}

// a / b = a * inverse(b)
bool divide(const Matrix& a, const Matrix& b, Matrix& result) {
    Matrix inv;
    if (!inverse(b, inv)) return false;
    return multiply(a, inv, result);
}

#endif
