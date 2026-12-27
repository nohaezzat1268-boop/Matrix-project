// Matrix.h - Shared by Khadija, Jana, Lama, Noha
#ifndef MATRIX_H
#define MATRIX_H

#include "Complex.h"
#include <string>
#include <sstream>

using namespace std;

const int MAX_SIZE = 100;

class Matrix {
private:
    Complex data[MAX_SIZE][MAX_SIZE];
    int rows;
    int cols;

public:
    // =========================================================================
    // KHADIJA: Constructor, Getters/Setters, parseMatrix(), toString()
    // =========================================================================
    Matrix() : rows(0), cols(0) {}
    Matrix(int r, int c) : rows(r), cols(c) {}

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    Complex get(int r, int c) const { return data[r][c]; }
    void set(int r, int c, const Complex& val) { data[r][c] = val; }

    bool parseMatrix(const string& input) {
        size_t start = input.find_first_not_of(" \t\r\n");
        size_t end = input.find_last_not_of(" \t\r\n");
        if (start == string::npos || end == string::npos) return false;

        string s = input.substr(start, end - start + 1);
        if (s.length() < 3 || s.front() != '[' || s.back() != ']') return false;

        string body = s.substr(1, s.length() - 2);
        if (body.empty()) return false;

        rows = 0;
        cols = -1;

        size_t pos = 0;
        while (pos <= body.length()) {
            size_t semi = body.find(';', pos);
            string rowStr;
            if (semi == string::npos) {
                rowStr = body.substr(pos);
                pos = body.length() + 1;
            } else {
                rowStr = body.substr(pos, semi - pos);
                pos = semi + 1;
                if (pos == body.length()) return false;
            }

            if (rows >= MAX_SIZE) return false;

            istringstream iss(rowStr);
            string token;
            int currentCols = 0;
            while (iss >> token) {
                if (currentCols >= MAX_SIZE) return false;
                Complex val;
                if (!Complex::parseComplex(token, val)) return false;
                data[rows][currentCols] = val;
                currentCols++;
            }

            if (currentCols == 0) return false;
            if (cols == -1) cols = currentCols;
            else if (currentCols != cols) return false;

            rows++;
        }

        return (rows > 0 && cols > 0);
    }

    string toString() const {
        ostringstream ss;
        ss << "[";
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                ss << data[i][j].toString();
                if (j < cols - 1) ss << " ";
            }
            if (i < rows - 1) ss << ";";
        }
        ss << "]";
        return ss.str();
    }

    // =========================================================================
    // JANA: add(), subtract(), transpose()
    // =========================================================================
    bool add(const Matrix& other, Matrix& result) const {
        if (rows != other.rows || cols != other.cols) return false;
        result = Matrix(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return true;
    }

    bool subtract(const Matrix& other, Matrix& result) const {
        if (rows != other.rows || cols != other.cols) return false;
        result = Matrix(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[i][j] = data[i][j] - other.data[i][j];
        return true;
    }

    Matrix transpose() const {
        Matrix result(cols, rows);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[j][i] = data[i][j];
        return result;
    }

    // =========================================================================
    // LAMA: multiply(), power(), determinant()
    // =========================================================================
    bool multiply(const Matrix& other, Matrix& result) const {
        if (cols != other.rows) return false;
        result = Matrix(rows, other.cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < other.cols; ++j) {
                Complex sum(0, 0);
                for (int k = 0; k < cols; ++k) {
                    sum = sum + (data[i][k] * other.data[k][j]);
                }
                result.data[i][j] = sum;
            }
        }
        return true;
    }

    bool power(int exp, Matrix& result) const {
        if (rows != cols || exp <= 0) return false;
        result = *this;
        for (int p = 1; p < exp; ++p) {
            Matrix temp;
            result.multiply(*this, temp);
            result = temp;
        }
        return true;
    }

    bool determinant(Complex& detOut) const {
        if (rows != cols) return false;
        int n = rows;
        Matrix temp = *this;
        Complex det(1.0f, 0.0f);
        int swaps = 0;

        for (int i = 0; i < n; ++i) {
            int pivot = i;
            for (int r = i + 1; r < n; ++r) {
                if (temp.data[r][i].magnitudeSq() > temp.data[pivot][i].magnitudeSq()) {
                    pivot = r;
                }
            }

            if (temp.data[pivot][i].isZero()) {
                detOut = Complex(0.0f, 0.0f);
                return true;
            }

            if (pivot != i) {
                for (int c = 0; c < n; ++c) {
                    Complex sw = temp.data[i][c];
                    temp.data[i][c] = temp.data[pivot][c];
                    temp.data[pivot][c] = sw;
                }
                swaps++;
            }

            det = det * temp.data[i][i];

            for (int r = i + 1; r < n; ++r) {
                Complex factor = temp.data[r][i] / temp.data[i][i];
                for (int c = i; c < n; ++c) {
                    temp.data[r][c] = temp.data[r][c] - (factor * temp.data[i][c]);
                }
            }
        }

        if (swaps % 2 != 0) det = Complex(0.0f, 0.0f) - det;
        detOut = det;
        return true;
    }

    // =========================================================================
    // NOHA: inverse(), divide()
    // =========================================================================
    bool inverse(Matrix& invOut) const {
        if (rows != cols) return false;
        int n = rows;
        Matrix a = *this;
        invOut = Matrix(n, n);

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                invOut.data[i][j] = (i == j) ? Complex(1.0f, 0.0f) : Complex(0.0f, 0.0f);

        for (int i = 0; i < n; ++i) {
            int pivot = i;
            for (int r = i + 1; r < n; ++r) {
                if (a.data[r][i].magnitudeSq() > a.data[pivot][i].magnitudeSq()) {
                    pivot = r;
                }
            }

            if (a.data[pivot][i].isZero()) return false;

            if (pivot != i) {
                for (int c = 0; c < n; ++c) {
                    Complex sw1 = a.data[i][c]; a.data[i][c] = a.data[pivot][c]; a.data[pivot][c] = sw1;
                    Complex sw2 = invOut.data[i][c]; invOut.data[i][c] = invOut.data[pivot][c]; invOut.data[pivot][c] = sw2;
                }
            }

            Complex diag = a.data[i][i];
            for (int c = 0; c < n; ++c) {
                a.data[i][c] = a.data[i][c] / diag;
                invOut.data[i][c] = invOut.data[i][c] / diag;
            }

            for (int r = 0; r < n; ++r) {
                if (r != i) {
                    Complex factor = a.data[r][i];
                    for (int c = 0; c < n; ++c) {
                        a.data[r][c] = a.data[r][c] - (factor * a.data[i][c]);
                        invOut.data[r][c] = invOut.data[r][c] - (factor * invOut.data[i][c]);
                    }
                }
            }
        }
        return true;
    }

    bool divide(const Matrix& other, Matrix& result) const {
        Matrix invOther;
        if (!other.inverse(invOther)) return false;
        return this->multiply(invOther, result);
    }
};

#endif