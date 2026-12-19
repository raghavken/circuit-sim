#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "solver/Matrix.h"

// Thrown when A is (numerically) singular. In circuit terms this usually means
// a floating node (no DC path to ground) or a loop made only of voltage sources.
class SingularMatrixError : public std::runtime_error {
public:
    explicit SingularMatrixError(const std::string& msg) : std::runtime_error(msg) {}
};

// LU decomposition with partial (row) pivoting:   P A = L U
//
// Storage convention (expected by L(), U() and the tests):
//   * LU_ holds both factors packed into one matrix:
//       - strictly below the diagonal: the multipliers of L (L's unit diagonal is implicit)
//       - on and above the diagonal:  U
//   * perm_[i] = index of the ORIGINAL row of A that ended up in row i.
//     So row i of (P A) is row perm_[i] of A.
class LUSolver {
public:
    LUSolver() = default;

    // Factor A in place (copies A into LU_). Throws SingularMatrixError if a
    // pivot is (numerically) zero. Throws std::invalid_argument if A is not square.
    void factor(const Matrix& A);                         // TODO (you)

    // Solve A x = b using the stored factorisation.
    std::vector<double> solve(const std::vector<double>& b) const;   // TODO (you)

    // Convenience: factor + solve in one go.
    static std::vector<double> solve(const Matrix& A, const std::vector<double>& b);

    // Unpacked factors, for testing and debugging. Valid after factor().
    Matrix L() const;
    Matrix U() const;
    const std::vector<int>& permutation() const { return perm_; }
    bool factored() const { return factored_; }

private:
    Matrix LU_;
    std::vector<int> perm_;
    bool factored_ = false;
};
