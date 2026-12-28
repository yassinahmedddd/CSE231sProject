// Determinant.h - Student 5
// The struct Complex with its operations, and the determinant.
#ifndef DETERMINANT_H
#define DETERMINANT_H

#include "Matrix.h"
#include <cmath>
using namespace std;

// One complex number. We use double inside the long calculations
// to keep the rounding error small.
struct Complex {
    double re;
    double im;
};

Complex multiplyComplex(Complex a, Complex b) {
    Complex c;
    c.re = a.re * b.re - a.im * b.im;
    c.im = a.re * b.im + a.im * b.re;
    return c;
}

// a / b = a * conjugate(b) / |b|^2
Complex divideComplex(Complex a, Complex b) {
    double d = b.re * b.re + b.im * b.im;
    Complex c;
    c.re = (a.re * b.re + a.im * b.im) / d;
    c.im = (a.im * b.re - a.re * b.im) / d;
    return c;
}

// The absolute value |a|
double sizeOf(Complex a) {
    return sqrt(a.re * a.re + a.im * a.im);
}

// Gaussian elimination: make all the values under the diagonal zero, then
// the determinant is the product of the diagonal.
// Every swap of two rows changes the sign.
bool determinant(const Matrix& a, Complex& det) {
    if (!isSquare(a)) return false;

    int n = a.getRows();
    static Complex w[MAX_SIZE][MAX_SIZE];   // working copy of a
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            w[i][j].re = a.getRe(i, j);
            w[i][j].im = a.getIm(i, j);
        }
    }

    det.re = 1;
    det.im = 0;
    for (int col = 0; col < n; col++) {
        // The pivot is the biggest value in the column, from the diagonal down.
        int pivot = col;
        for (int i = col + 1; i < n; i++) {
            if (sizeOf(w[i][col]) > sizeOf(w[pivot][col])) pivot = i;
        }
        if (sizeOf(w[pivot][col]) == 0) {
            det.re = 0;
            det.im = 0;
            return true;
        }

        if (pivot != col) {
            for (int j = 0; j < n; j++) {
                Complex t = w[col][j];
                w[col][j] = w[pivot][j];
                w[pivot][j] = t;
            }
            det.re = -det.re;
            det.im = -det.im;
        }
        det = multiplyComplex(det, w[col][col]);

        // row i = row i - factor * pivot row
        for (int i = col + 1; i < n; i++) {
            Complex factor = divideComplex(w[i][col], w[col][col]);
            for (int j = col; j < n; j++) {
                Complex p = multiplyComplex(factor, w[col][j]);
                w[i][j].re -= p.re;
                w[i][j].im -= p.im;
            }
        }
    }
    return true;
}

#endif
