#include "solver/Matrix.h"

#include <cassert>
#include <cmath>
#include <iomanip>
#include <ostream>
#include <stdexcept>

// ===========================================================================
// TODO(you): implement Matrix. See Matrix.h for the interface.
//
// Storage: data_ is a flat std::vector<double> of rows_*cols_ entries in
// ROW-MAJOR order, so element (i, j) lives at data_[i * cols_ + j].
// ===========================================================================

// Allocate rows*cols entries, all set to `fill`.
Matrix::Matrix(std::size_t rows, std::size_t cols, double fill) {
    (void)rows; (void)cols; (void)fill;
    throw std::logic_error("not implemented: Matrix::Matrix");
}

// n x n matrix with ones on the diagonal.
Matrix Matrix::identity(std::size_t n) {
    (void)n;
    throw std::logic_error("not implemented: Matrix::identity");
}

// Element access. Consider assert()-ing that i and j are in range.
double& Matrix::operator()(std::size_t i, std::size_t j) {
    (void)i; (void)j;
    throw std::logic_error("not implemented: Matrix::operator()");
}

double Matrix::operator()(std::size_t i, std::size_t j) const {
    (void)i; (void)j;
    throw std::logic_error("not implemented: Matrix::operator() const");
}

// Set every entry to `value`.
void Matrix::fill(double value) {
    (void)value;
    throw std::logic_error("not implemented: Matrix::fill");
}

// Swap two whole rows. You'll need this for pivoting in LUSolver.
void Matrix::swapRows(std::size_t a, std::size_t b) {
    (void)a; (void)b;
    throw std::logic_error("not implemented: Matrix::swapRows");
}

// Largest absolute value of any entry (0 for an empty matrix).
double Matrix::maxAbs() const {
    throw std::logic_error("not implemented: Matrix::maxAbs");
}

// Pretty-print, one row per line. For debugging only, so any format is fine.
void Matrix::print(std::ostream& os, int precision) const {
    (void)os; (void)precision;
    throw std::logic_error("not implemented: Matrix::print");
}

// Matrix product. Throw std::invalid_argument if A.cols() != B.rows().
Matrix operator*(const Matrix& A, const Matrix& B) {
    (void)A; (void)B;
    throw std::logic_error("not implemented: Matrix * Matrix");
}

// Matrix-vector product. Throw std::invalid_argument if A.cols() != x.size().
std::vector<double> operator*(const Matrix& A, const std::vector<double>& x) {
    (void)A; (void)x;
    throw std::logic_error("not implemented: Matrix * vector");
}
