#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "elements/Element.h"

// A parsed circuit: a set of named nodes plus the elements connecting them.
//
// Naming rules (case-insensitive):
//   * Node names are normalised to lower case. "0" and "gnd" are ground.
//   * Element names are normalised to UPPER case ("r1" -> "R1") and must be unique.
//
// Node indices: ground = GROUND (-1), other nodes 0..numNodes()-1 in order of
// first appearance in the netlist.
class Circuit {
public:
    static constexpr int GROUND = -1;

    Circuit() = default;
    Circuit(Circuit&&) = default;
    Circuit& operator=(Circuit&&) = default;

    // Index for a node name, creating the node if it doesn't exist yet.
    int getOrCreateNode(const std::string& name);

    // Index for an existing node name (GROUND for "0"/"gnd").
    // Throws std::out_of_range if the node doesn't exist.
    int findNode(const std::string& name) const;

    int numNodes() const { return static_cast<int>(nodeNames_.size()); }
    const std::string& nodeName(int index) const;

    // Takes ownership. Throws std::invalid_argument on a duplicate name.
    void addElement(std::unique_ptr<Element> element);

    const std::vector<std::unique_ptr<Element>>& elements() const { return elements_; }
    Element* findElement(const std::string& name) const;  // nullptr if not found

    static std::string normalizeNodeName(const std::string& name);
    static std::string normalizeElementName(const std::string& name);
    static bool isGroundName(const std::string& normalizedName);

private:
    std::unordered_map<std::string, int> nodeIndex_;
    std::vector<std::string> nodeNames_;
    std::vector<std::unique_ptr<Element>> elements_;
    std::unordered_map<std::string, Element*> elementByName_;
};
