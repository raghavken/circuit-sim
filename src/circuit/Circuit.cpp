#include "circuit/Circuit.h"

#include <stdexcept>

// ===========================================================================
// TODO(you): implement Circuit. See Circuit.h for the naming rules.
//
// Members you have to work with:
//   nodeIndex_      name -> index     (ground is never stored)
//   nodeNames_      index -> name
//   elements_       owns the elements (unique_ptr)
//   elementByName_  name -> raw pointer into elements_, for lookup
// ===========================================================================

// Lower-case copy of `name` (std::tolower on each char).
std::string Circuit::normalizeNodeName(const std::string& name) {
    (void)name;
    throw std::logic_error("not implemented: Circuit::normalizeNodeName");
}

// Upper-case copy of `name`.
std::string Circuit::normalizeElementName(const std::string& name) {
    (void)name;
    throw std::logic_error("not implemented: Circuit::normalizeElementName");
}

// True for "0" and "gnd" (input is already normalised).
bool Circuit::isGroundName(const std::string& normalizedName) {
    (void)normalizedName;
    throw std::logic_error("not implemented: Circuit::isGroundName");
}

// Normalise the name. Ground -> GROUND. Known name -> its index.
// New name -> next index (0, 1, 2, ... in order of first appearance).
int Circuit::getOrCreateNode(const std::string& name) {
    (void)name;
    throw std::logic_error("not implemented: Circuit::getOrCreateNode");
}

// Like getOrCreateNode, but throw std::out_of_range for an unknown name.
int Circuit::findNode(const std::string& name) const {
    (void)name;
    throw std::logic_error("not implemented: Circuit::findNode");
}

// Index -> name. GROUND -> "0". Hint: return a reference to a static string for ground.
const std::string& Circuit::nodeName(int index) const {
    (void)index;
    throw std::logic_error("not implemented: Circuit::nodeName");
}

// Take ownership of the element. Throw std::invalid_argument for null or a duplicate name.
// (Element names arrive already normalised by the parser.)
void Circuit::addElement(std::unique_ptr<Element> element) {
    (void)element;
    throw std::logic_error("not implemented: Circuit::addElement");
}

// Look up by name (normalise first). nullptr if not found.
Element* Circuit::findElement(const std::string& name) const {
    (void)name;
    throw std::logic_error("not implemented: Circuit::findElement");
}
