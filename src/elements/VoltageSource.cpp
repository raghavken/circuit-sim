#include "elements/VoltageSource.h"

#include <stdexcept>

#include "analysis/MNASystem.h"

VoltageSource::VoltageSource(std::string name, int nPlus, int nMinus, double voltage)
    : Element(std::move(name)), nPlus_(nPlus), nMinus_(nMinus), voltage_(voltage) {}

// ===========================================================================
// TODO(you): stamp a voltage source.
//
// A voltage source fixes a voltage difference, but its current could be
// anything. Pure nodal analysis can't express that, which is why MNA adds the
// source's current as an extra unknown  i = x[k],  k = branchIndex().
//
// You need two things:
//   1. The current i shows up in the KCL rows of n+ and n-.
//      With the convention in VoltageSource.h (i flows from n+ into the
//      source), i LEAVES node n+ and ENTERS node n-.
//      -> which entries in column k?
//   2. Row k is the new constraint equation:  v(n+) - v(n-) = V.
//      -> which entries in row k, and what goes in b[k]?
//
// When you're done, the four entries you add to A form a pattern that is the
// transpose of itself. Notice that A(k,k) stays 0. That zero on the diagonal
// is exactly why your LU solver needs pivoting.
// ===========================================================================
void VoltageSource::stamp(MNASystem& sys) const {
    (void)sys;  // remove once implemented
    throw std::logic_error("not implemented: VoltageSource::stamp");
}
