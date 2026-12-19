#include "elements/CurrentSource.h"

#include <stdexcept>

#include "analysis/MNASystem.h"

CurrentSource::CurrentSource(std::string name, int nPlus, int nMinus, double current)
    : Element(std::move(name)), nPlus_(nPlus), nMinus_(nMinus), current_(current) {}

// ===========================================================================
// TODO(you): stamp a current source.
//
// The simplest stamp: a known current doesn't depend on any unknown, so it
// touches only the right-hand side b (never A).
//
// Remember the KCL row convention from Resistor.cpp:
//     (currents leaving through elements) = (currents injected by sources)
// Which node gets +I and which gets -I? Use sys.addB(row, value).
// ===========================================================================
void CurrentSource::stamp(MNASystem& sys) const {
    (void)sys;  // remove once implemented
    throw std::logic_error("not implemented: CurrentSource::stamp");
}
