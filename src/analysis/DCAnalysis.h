#pragma once

#include <map>
#include <string>
#include <vector>

#include "circuit/Circuit.h"

// Result of a DC operating-point analysis.
struct DCResult {
    std::map<std::string, double> nodeVoltages;    // key: node name (lower case), ground excluded
    std::map<std::string, double> branchCurrents;  // key: element name (upper case), e.g. "V1"

    // Case-insensitive lookups. voltage("0") / voltage("gnd") return 0.
    // Both throw std::out_of_range for unknown names.
    double voltage(const std::string& node) const;
    double current(const std::string& element) const;
};

class DCAnalysis {
public:
    // Builds and solves the MNA system for `circuit`.
    // Throws SingularMatrixError for ill-posed circuits (floating nodes,
    // voltage-source loops).
    // Takes a non-const Circuit because it assigns branch indices to elements.
    static DCResult run(Circuit& circuit);  // TODO (you)

    // Provided: turns the solution vector x back into named results.
    static DCResult makeResult(const Circuit& circuit, const std::vector<double>& x);
};
