#include <cmath>

#include "TestFramework.h"
#include "solver/LUSolver.h"

namespace {
Matrix fromRows(std::initializer_list<std::initializer_list<double>> rows) {
    Matrix M(rows.size(), rows.begin()->size());
    std::size_t i = 0;
    for (const auto& r : rows) {
        std::size_t j = 0;
        for (double v : r) M(i, j++) = v;
        ++i;
    }
    return M;
}
}  // namespace

// 1. Textbook 3x3 system with a known exact solution.
TEST(lu_solves_3x3) {
    Matrix A = fromRows({{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}});
    std::vector<double> b = {8, -11, -3};
    auto x = LUSolver::solve(A, b);
    EXPECT_NEAR(x[0], 2.0, 1e-12);
    EXPECT_NEAR(x[1], 3.0, 1e-12);
    EXPECT_NEAR(x[2], -1.0, 1e-12);
}

// 2. A(0,0) = 0: without row swaps you divide by zero.
//    MNA matrices with voltage sources look like this (zero diagonal in the branch rows).
TEST(lu_needs_pivoting) {
    Matrix A = fromRows({{0, 1}, {1, 1}});
    auto x = LUSolver::solve(A, {2, 3});
    EXPECT_NEAR(x[0], 1.0, 1e-12);
    EXPECT_NEAR(x[1], 2.0, 1e-12);
}

// 3. Row 2 = 2 * row 1, so the matrix is singular.
TEST(lu_detects_singular) {
    Matrix A = fromRows({{1, 2}, {2, 4}});
    LUSolver lu;
    EXPECT_THROW(lu.factor(A), SingularMatrixError);
}

// 4. Identity solve, then check the factorisation itself:
//    L unit lower-triangular, U upper-triangular, |L_ij| <= 1, and L*U == P*A.
TEST(lu_factor_reconstructs) {
    {
        auto x = LUSolver::solve(Matrix::identity(3), {4, 5, 6});
        EXPECT_NEAR(x[0], 4.0, 1e-15);
        EXPECT_NEAR(x[1], 5.0, 1e-15);
        EXPECT_NEAR(x[2], 6.0, 1e-15);
    }

    Matrix A = fromRows({{1, 2, 0, 3}, {4, 0, 1, 2}, {0, 5, 2, 1}, {2, 1, 3, 0}});
    LUSolver lu;
    lu.factor(A);
    EXPECT_TRUE(lu.factored());
    Matrix L = lu.L(), U = lu.U();
    const auto& p = lu.permutation();
    const std::size_t n = A.rows();
    EXPECT_TRUE(p.size() == n);

    Matrix PA(n, n);
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j) PA(i, j) = A(static_cast<std::size_t>(p[i]), j);

    Matrix LU = L * U;
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j) {
            EXPECT_NEAR(LU(i, j), PA(i, j), 1e-12);
            if (j > i) EXPECT_NEAR(L(i, j), 0.0, 0.0);
            if (j < i) EXPECT_NEAR(U(i, j), 0.0, 0.0);
            if (j < i) EXPECT_TRUE(std::abs(L(i, j)) <= 1.0);  // partial pivoting property
        }
}
