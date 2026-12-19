#pragma once

#include "elements/Element.h"

// Independent DC current source.   Netlist:  I<name> n+ n- [DC] value
//
// Convention (same as SPICE): current `value` flows from n+, THROUGH the
// source, and out into n-. So it is drawn out of n+ and INJECTED into n-.
// Example: "I1 0 1 1m" pushes 1 mA into node 1.
class CurrentSource : public Element {
public:
    CurrentSource(std::string name, int nPlus, int nMinus, double current);

    int nPlus() const { return nPlus_; }
    int nMinus() const { return nMinus_; }
    double current() const { return current_; }

    void stamp(MNASystem& sys) const override;  // TODO (you)

private:
    int nPlus_, nMinus_;
    double current_;
};
