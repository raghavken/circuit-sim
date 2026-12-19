#include "analysis/MNASystem.h"

#include <stdexcept>

// ===========================================================================
// TODO(you): implement MNASystem. See MNASystem.h for the layout of x.
// ===========================================================================

// Allocate an n x n matrix A and a length-n vector b of zeros, n = numNodes + numBranches.
// Throw std::invalid_argument if either count is negative.
// (Hint: use the constructor's member initialiser list for A_ and b_.)
MNASystem::MNASystem(int numNodes, int numBranches) : numNodes_(numNodes), numBranches_(numBranches) {
    throw std::logic_error("not implemented: MNASystem::MNASystem");
}

// A(row, col) += value. If row or col is negative (ground), do NOTHING.
// That single rule is what keeps every element's stamp free of ground special cases.
// Throw std::out_of_range if an index is >= size().
void MNASystem::addA(int row, int col, double value) {
    (void)row; (void)col; (void)value;
    throw std::logic_error("not implemented: MNASystem::addA");
}

// b(row) += value, with the same ground rule.
void MNASystem::addB(int row, double value) {
    (void)row; (void)value;
    throw std::logic_error("not implemented: MNASystem::addB");
}

// Zero out A and b.
void MNASystem::clear() {
    throw std::logic_error("not implemented: MNASystem::clear");
}
