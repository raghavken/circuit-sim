#pragma once

#include <string>
#include <utility>

class MNASystem;

// Base class for every circuit element.
//
// Each element knows how to "stamp" its contribution into the MNA system.
// The analysis code never needs to know what kind of element it is holding.
// Adding a new component (capacitor, diode, ...) means writing a new subclass.
class Element {
public:
    explicit Element(std::string name) : name_(std::move(name)) {}
    virtual ~Element() = default;

    Element(const Element&) = delete;
    Element& operator=(const Element&) = delete;

    const std::string& name() const { return name_; }

    // How many extra branch-current unknowns this element adds to x.
    // Resistors and current sources: 0. Voltage sources: 1. (Inductors: 1, later.)
    virtual int numBranchCurrents() const { return 0; }

    // Absolute index of this element's branch current in x (see MNASystem.h).
    // Set by the analysis before stamping. -1 = has no branch current.
    int branchIndex() const { return branchIndex_; }
    void setBranchIndex(int idx) { branchIndex_ = idx; }

    // Add this element's contribution to A and b.
    virtual void stamp(MNASystem& sys) const = 0;

private:
    std::string name_;
    int branchIndex_ = -1;
};
