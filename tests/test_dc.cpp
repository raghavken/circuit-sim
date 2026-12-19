// DC operating-point tests. Every expected value was worked out by hand. Try
// re-deriving a couple: if your simulator and your pencil disagree, one of
// them is wrong.

#include "TestFramework.h"
#include "analysis/DCAnalysis.h"
#include "netlist/Parser.h"
#include "solver/LUSolver.h"

namespace {
DCResult solve(const std::string& netlist) {
    Circuit c = parseNetlist(netlist);
    return DCAnalysis::run(c);
}
constexpr double TOL = 1e-9;
}  // namespace

// 8. Voltage divider. 10 V across 2 kOhm -> 5 mA. The source delivers power,
//    so by the SPICE convention I(V1) is negative.
TEST(dc_voltage_divider) {
    auto r = solve("V1 1 0 10\nR1 1 2 1k\nR2 2 0 1k\n");
    EXPECT_NEAR(r.voltage("1"), 10.0, TOL);
    EXPECT_NEAR(r.voltage("2"), 5.0, TOL);
    EXPECT_NEAR(r.current("V1"), -5e-3, TOL);
}

// 9. 1 mA pushed into node 1 (I1 0 1 -> injected into n- = node 1) through 2 kOhm -> 2 V.
TEST(dc_current_source_resistor) {
    auto r = solve("I1 0 1 1m\nR1 1 0 2k\n");
    EXPECT_NEAR(r.voltage("1"), 2.0, TOL);
}

// 10. Superposition: divider gives 5 V; the 1 mA source sees 1k||1k = 500 Ohm -> +0.5 V.
TEST(dc_superposition) {
    auto r = solve("V1 1 0 10\nR1 1 2 1k\nR2 2 0 1k\nI1 0 2 1m\n");
    EXPECT_NEAR(r.voltage("2"), 5.5, TOL);
    // KCL at node 1: current from V1 into R1 = (10 - 5.5)/1k = 4.5 mA
    EXPECT_NEAR(r.current("V1"), -4.5e-3, TOL);
}

// 11. Stacked sources: V(2) = 5 + 3 = 8 V, 8 mA through R1, the same current through both sources.
TEST(dc_stacked_sources) {
    auto r = solve("V1 1 0 5\nV2 2 1 3\nR1 2 0 1k\n");
    EXPECT_NEAR(r.voltage("1"), 5.0, TOL);
    EXPECT_NEAR(r.voltage("2"), 8.0, TOL);
    EXPECT_NEAR(r.current("V1"), -8e-3, TOL);
    EXPECT_NEAR(r.current("V2"), -8e-3, TOL);
}

// 12. Balanced Wheatstone bridge: R1/R2 == R3/R4, so no current flows through R5.
TEST(dc_balanced_bridge) {
    auto r = solve(
        "V1 1 0 10\n"
        "R1 1 2 1k\nR2 2 0 2k\n"
        "R3 1 3 1k\nR4 3 0 2k\n"
        "R5 2 3 500\n");
    EXPECT_NEAR(r.voltage("2"), 20.0 / 3.0, TOL);
    EXPECT_NEAR(r.voltage("3"), 20.0 / 3.0, TOL);
    const double iR5 = (r.voltage("2") - r.voltage("3")) / 500.0;
    EXPECT_NEAR(iR5, 0.0, 1e-12);
    // Two parallel 3k legs -> 1.5k total -> 6.667 mA
    EXPECT_NEAR(r.current("V1"), -10.0 / 1500.0, TOL);
}

// 13. Unbalanced bridge without the cross resistor: two independent dividers.
TEST(dc_unbalanced_bridge) {
    auto r = solve(
        "V1 1 0 10\n"
        "R1 1 2 1k\nR2 2 0 2k\n"
        "R3 1 3 2k\nR4 3 0 1k\n");
    EXPECT_NEAR(r.voltage("2"), 20.0 / 3.0, TOL);
    EXPECT_NEAR(r.voltage("3"), 10.0 / 3.0, TOL);
}

// 14. Nodes 1 and 2 have no path to ground, so their absolute voltage is
//     undefined. The matrix [[g,-g],[-g,g]] is singular.
TEST(dc_floating_node_is_singular) {
    Circuit c = parseNetlist("R1 1 2 1k\n");
    EXPECT_THROW(DCAnalysis::run(c), SingularMatrixError);
}

// 15. Two ideal sources forcing different voltages on the same node is a
//     contradiction (and the branch currents are undetermined): singular.
TEST(dc_voltage_source_loop_is_singular) {
    Circuit c = parseNetlist("V1 1 0 5\nV2 1 0 3\n");
    EXPECT_THROW(DCAnalysis::run(c), SingularMatrixError);
}
