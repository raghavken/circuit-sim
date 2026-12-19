#include "elements/Resistor.h"

#include <stdexcept>

#include "analysis/MNASystem.h"

Resistor::Resistor(std::string name, int n1, int n2, double resistance)
    : Element(std::move(name)), n1_(n1), n2_(n2), resistance_(resistance) {
    if (!(resistance > 0.0)) throw std::invalid_argument("Resistor " + this->name() + ": R must be > 0");
}

// ===========================================================================
// TODO(you): stamp a resistor.
//
// The KCL row for node k reads:
//     (sum of currents LEAVING node k through elements) = (current INJECTED into k by sources)
// Left side goes in A (times x), right side in b.
//
// The current leaving n1 through this resistor is  g * (v_n1 - v_n2),  g = 1/R.
// The current leaving n2 is the negative of that.
//
// Work out which four entries of A that adds to (rows n1, n2; columns n1, n2)
// and with which signs. Use sys.addA(row, col, value). It ignores ground (-1)
// for you, so a resistor to ground needs no special case.
//
// Sanity check: the result should be symmetric, and each row should sum to
// zero when neither node is ground. Why is that physically true?
// ===========================================================================
void Resistor::stamp(MNASystem& sys) const {
    (void)sys;  // remove once implemented
    throw std::logic_error("not implemented: Resistor::stamp");
}
