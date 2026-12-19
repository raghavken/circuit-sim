#include "netlist/Parser.h"

#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>

#include "elements/CurrentSource.h"
#include "elements/Resistor.h"
#include "elements/VoltageSource.h"

// ===========================================================================
// TODO(you): parse a SPICE number. See Parser.h for the rules.
//
// Hints:
//   * std::strtod(str, &end) parses the leading number and tells you where it
//     stopped. If end == str, there was no number at all.
//   * What's left is the suffix. Lower-case it and check "meg" BEFORE 'm'.
//   * Anything left must be letters only ("10kohm" ok, "1x2" and "1.5.3" not).
// ===========================================================================
double parseValue(const std::string& token) {
    (void)token;
    throw std::logic_error("not implemented: parseValue");
}

// ===========================================================================
// TODO(you): parse a whole netlist. See Parser.h for the format.
//
// For each line (keep a line counter, starting at 1):
//   1. Strip a trailing '\r' and anything after ';'. Split on whitespace
//      (an std::istringstream with >> works well).
//   2. Skip blank lines and lines starting with '*'.
//   3. ".end" stops parsing. Any other '.' directive is a ParseError.
//   4. The first letter (case-insensitive) picks the element: R, V, I.
//      Expected tokens: name n1 n2 value. V and I may have "DC" before the value.
//      Wrong count, unknown type, bad number, R <= 0 -> throw ParseError(lineNo, msg).
//   5. Nodes: circuit.getOrCreateNode(token). Name: Circuit::normalizeElementName.
//      circuit.addElement(std::make_unique<Resistor>(name, n1, n2, value)) etc.
//      A duplicate name throws std::invalid_argument. Turn it into a ParseError
//      so the line number gets reported.
// ===========================================================================
Circuit parseNetlist(const std::string& text) {
    (void)text;
    throw std::logic_error("not implemented: parseNetlist");
}

// Read the whole file into a string and call parseNetlist.
// Throw std::runtime_error if the file can't be opened.
Circuit parseNetlistFile(const std::string& path) {
    (void)path;
    throw std::logic_error("not implemented: parseNetlistFile");
}
