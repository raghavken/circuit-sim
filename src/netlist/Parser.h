#pragma once

#include <stdexcept>
#include <string>

#include "circuit/Circuit.h"

// Thrown on malformed netlist input. what() is "line N: <message>".
class ParseError : public std::runtime_error {
public:
    ParseError(int line, const std::string& msg)
        : std::runtime_error("line " + std::to_string(line) + ": " + msg), line_(line) {}
    int line() const { return line_; }

private:
    int line_;
};

// Netlist format (SPICE-like, case-insensitive):
//
//   * comment line            (also: anything after ';' on a line)
//   R<name> <n1> <n2> <value>
//   V<name> <n+> <n-> [DC] <value>
//   I<name> <n+> <n-> [DC] <value>
//   .end                      (optional; stops parsing)
//
// Unlike real SPICE, the first line is NOT treated as a title.
// Nodes "0" and "gnd" are ground. Values accept SI suffixes, see parseValue().
Circuit parseNetlist(const std::string& text);
Circuit parseNetlistFile(const std::string& path);

// Parse a SPICE number: "1k" -> 1e3, "4.7u" -> 4.7e-6, "1meg" -> 1e6, "2.2e-3" -> 0.0022.
// Suffixes: f p n u m k meg g t. Trailing letters after the suffix (units)
// are ignored, so "10kohm" = 1e4 and "5V" = 5.
// Classic SPICE gotcha: "1F" is 1 FEMTO, not 1 farad, and "1M" is 1 MILLI.
// Throws std::invalid_argument on garbage.
double parseValue(const std::string& token);
