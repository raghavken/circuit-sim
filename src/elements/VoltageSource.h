#pragma once

#include "elements/Element.h"

// Independent DC voltage source.   Netlist:  V<name> n+ n- [DC] value
//
// Enforces  v(n+) - v(n-) = V.
//
// Branch current convention (same as SPICE): the unknown i flows from n+,
// THROUGH the source, out of n-. A source that is delivering power therefore
// reports a NEGATIVE current. (Divider test: I(V1) = -5 mA.)
class VoltageSource : public Element {
public:
    VoltageSource(std::string name, int nPlus, int nMinus, double voltage);

    int nPlus() const { return nPlus_; }
    int nMinus() const { return nMinus_; }
    double voltage() const { return voltage_; }

    int numBranchCurrents() const override { return 1; }
    void stamp(MNASystem& sys) const override;  // TODO (you)

private:
    int nPlus_, nMinus_;
    double voltage_;
};
