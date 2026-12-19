#include <cstdio>
#include <exception>
#include <iostream>

#include "analysis/DCAnalysis.h"
#include "netlist/Parser.h"

// ===========================================================================
// TODO(you): the command-line program.   Usage: circuitsim <netlist.cir>
//
//   1. Check argc. Print a usage message and return 2 if it's wrong.
//   2. parseNetlistFile(argv[1]), then DCAnalysis::run(circuit).
//   3. Print each node voltage in netlist order (loop over circuit.nodeName(i)),
//      then each voltage-source current. Target output for examples/divider.cir:
//          DC operating point
//            V(1) = 10.000000
//            V(2) = 5.000000
//            I(V1) = -5.000000e-03
//   4. Catch std::exception, print "error: <what()>" to stderr, return 1.
// ===========================================================================
int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    std::cerr << "not implemented: main (see src/main.cpp)\n";
    return 1;
}
