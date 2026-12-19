#pragma once

#include <cstddef>
#include <iosfwd>
#include <vector>

// Dense, row-major matrix of doubles. Deliberately simple: an MNA matrix for
// a hobby circuit is small, so we can swap in a sparse format later.
class Matrix {
public:
    Matrix() = default;
    Matrix(std::size_t rows, std::size_t cols, double fill = 0.0);

    static Matrix identity(std::size_t n);

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    // Element access. Bounds-checked with assert() in Debug builds.
    double& operator()(std::size_t i, std::size_t j);
    double operator()(std::size_t i, std::size_t j) const;

    void fill(double value);
    void swapRows(std::size_t a, std::size_t b);

    // Largest |a_ij|. Handy for scale-aware tolerances.
    double maxAbs() const;

    void print(std::ostream& os, int precision = 4) const;

private:
    std::size_t rows_ = 0;
    std::size_t cols_ = 0;
    std::vector<double> data_;
};

Matrix operator*(const Matrix& A, const Matrix& B);
std::vector<double> operator*(const Matrix& A, const std::vector<double>& x);
