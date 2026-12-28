// Matrix.h - Student 3
// The class Matrix, the size checks, add, subtract and transpose.
#ifndef MATRIX_H
#define MATRIX_H

const int MAX_SIZE = 100;

// A matrix of complex numbers. The real parts and the imaginary parts
// are kept in two separate 2D arrays.
class Matrix {
private:
    int rows;
    int cols;
    float re[MAX_SIZE][MAX_SIZE];
    float im[MAX_SIZE][MAX_SIZE];

public:
    Matrix() {
        setSize(0, 0);
    }

    // Changes the size and fills the matrix with zeros.
    void setSize(int r, int c) {
        rows = r;
        cols = c;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                re[i][j] = 0;
                im[i][j] = 0;
            }
        }
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    float getRe(int i, int j) const { return re[i][j]; }
    float getIm(int i, int j) const { return im[i][j]; }

    void set(int i, int j, float real, float imag) {
        re[i][j] = real;
        im[i][j] = imag;
    }
};

bool sameSize(const Matrix& a, const Matrix& b) {
    return a.getRows() == b.getRows() && a.getCols() == b.getCols();
}

bool isSquare(const Matrix& a) {
    return a.getRows() == a.getCols();
}

// Every operation returns false when it is not allowed (ERROR).
bool add(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!sameSize(a, b)) return false;

    result.setSize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.set(i, j, a.getRe(i, j) + b.getRe(i, j),
                             a.getIm(i, j) + b.getIm(i, j));
        }
    }
    return true;
}

bool subtract(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!sameSize(a, b)) return false;

    result.setSize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.set(i, j, a.getRe(i, j) - b.getRe(i, j),
                             a.getIm(i, j) - b.getIm(i, j));
        }
    }
    return true;
}

// The rows of a become the columns of the result.
void transpose(const Matrix& a, Matrix& result) {
    result.setSize(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.set(j, i, a.getRe(i, j), a.getIm(i, j));
        }
    }
}

#endif
