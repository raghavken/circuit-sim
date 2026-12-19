#pragma once

#include "elements/Element.h"

// Linear resistor between nodes n1 and n2.   Netlist:  R<name> n1 n2 value
class Resistor : public Element {
public:
    Resistor(std::string name, int n1, int n2, double resistance);

    int n1() const { return n1_; }
    int n2() const { return n2_; }
    double resistance() const { return resistance_; }
    double conductance() const { return 1.0 / resistance_; }

    void stamp(MNASystem& sys) const override;  // TODO (you)

private:
    int n1_, n2_;
    double resistance_;
};
