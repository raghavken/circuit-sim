#pragma once

#include <vector>

#include "solver/Matrix.h"

// The linear system  A x = b  assembled by Modified Nodal Analysis.
//
// Unknown vector layout:
//     x = [ v_0, v_1, ..., v_{N-1},  i_0, i_1, ..., i_{M-1} ]
//           \___ node voltages ___/   \_ branch currents _/
//   * N = number of non-ground nodes, M = number of extra branch-current
//     unknowns (one per voltage source for now).
//   * Ground is NOT an unknown. It has index -1 (Circuit::GROUND).
//   * Element::branchIndex() is an ABSOLUTE row/column index into x,
//     i.e. it is already offset by N.
//
// Rows 0..N-1 are KCL equations (one per node). Rows N..N+M-1 are the extra
// constraint equations (e.g. "v+ - v- = V" for a voltage source).
class MNASystem {
public:
    MNASystem(int numNodes, int numBranches);

    int size() const { return numNodes_ + numBranches_; }
    int numNodes() const { return numNodes_; }
    int numBranches() const { return numBranches_; }

    // Add `value` to A(row, col) / b(row).
    // If row or col is negative (ground), the call is silently ignored, so
    // stamps can be written without "if (node != ground)" checks everywhere.
    void addA(int row, int col, double value);
    void addB(int row, double value);

    const Matrix& A() const { return A_; }
    const std::vector<double>& b() const { return b_; }

    void clear();  // zero A and b (reused every timestep / Newton iteration later)

private:
    int numNodes_;
    int numBranches_;
    Matrix A_;
    std::vector<double> b_;
};
