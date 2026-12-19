#include "analysis/DCAnalysis.h"

#include <stdexcept>

#include "analysis/MNASystem.h"
#include "solver/LUSolver.h"

// ===========================================================================
// TODO(you): the DC analysis driver. This is where it all comes together.
//
//   1. Count the unknowns:
//        N = circuit.numNodes()
//        M = sum over elements of e->numBranchCurrents()
//   2. Give each element with branch currents its absolute index into x:
//        the first such element gets N, the next N+1, ...  (e->setBranchIndex)
//   3. Build an MNASystem(N, M) and call e->stamp(sys) for every element.
//   4. Solve sys.A() x = sys.b() with your LUSolver.
//      (Optional: print sys.A() with Matrix::print to check it by hand.)
//   5. return makeResult(circuit, x);
//
// Edge case: a circuit with no unknowns at all (size 0). What should happen?
// Returning an empty result is fine.
// ===========================================================================
DCResult DCAnalysis::run(Circuit& circuit) {
    (void)circuit;  // remove once implemented
    throw std::logic_error("not implemented: DCAnalysis::run");
}

// ===========================================================================
// TODO(you): result helpers.
// ===========================================================================

// Turn the solution vector x back into named results:
//   * nodeVoltages[circuit.nodeName(i)] = x[i]   for each non-ground node i
//   * branchCurrents[e->name()] = x[e->branchIndex()]   for each element with a branch current
DCResult DCAnalysis::makeResult(const Circuit& circuit, const std::vector<double>& x) {
    (void)circuit; (void)x;
    throw std::logic_error("not implemented: DCAnalysis::makeResult");
}

// Look up a node voltage. Normalise the name with Circuit::normalizeNodeName.
// Ground ("0"/"gnd", see Circuit::isGroundName) returns 0. Unknown names throw std::out_of_range.
double DCResult::voltage(const std::string& node) const {
    (void)node;
    throw std::logic_error("not implemented: DCResult::voltage");
}

// Look up a branch current. Normalise with Circuit::normalizeElementName.
// Unknown names throw std::out_of_range.
double DCResult::current(const std::string& element) const {
    (void)element;
    throw std::logic_error("not implemented: DCResult::current");
}
