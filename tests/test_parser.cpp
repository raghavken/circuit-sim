#include <string>

#include "TestFramework.h"
#include "elements/CurrentSource.h"
#include "elements/Resistor.h"
#include "elements/VoltageSource.h"
#include "netlist/Parser.h"

// 5. SPICE number suffixes.
TEST(parser_si_suffixes) {
    EXPECT_NEAR(parseValue("100"), 100.0, 0.0);
    EXPECT_NEAR(parseValue("1k"), 1e3, 1e-12);
    EXPECT_NEAR(parseValue("4.7u"), 4.7e-6, 1e-20);
    EXPECT_NEAR(parseValue("1meg"), 1e6, 1e-6);
    EXPECT_NEAR(parseValue("1MEG"), 1e6, 1e-6);
    EXPECT_NEAR(parseValue("10m"), 1e-2, 1e-15);
    EXPECT_NEAR(parseValue("2.2n"), 2.2e-9, 1e-22);
    EXPECT_NEAR(parseValue("1e-3"), 1e-3, 1e-18);
    EXPECT_NEAR(parseValue("10kohm"), 1e4, 1e-9);
    EXPECT_NEAR(parseValue("5V"), 5.0, 0.0);
    EXPECT_THROW(parseValue("abc"), std::invalid_argument);
    EXPECT_THROW(parseValue("1.5.3"), std::invalid_argument);
}

// 6. Comments, blank lines, case-insensitivity, ground aliases.
TEST(parser_comments_case_ground) {
    Circuit c = parseNetlist(
        "* a comment line\n"
        "\n"
        "   \n"
        "v1 in GND dc 10   ; inline comment\n"
        "r1 IN out 1k\n"
        "R2 out 0 2k\n"
        "I1 0 out 1m\n"
        ".end\n"
        "R99 this line is after .end and ignored\n");

    EXPECT_TRUE(c.elements().size() == 4);
    EXPECT_TRUE(c.numNodes() == 2);  // "in" and "out"; ground is not a node
    EXPECT_TRUE(c.findNode("in") == c.findNode("IN"));
    EXPECT_TRUE(c.findNode("0") == Circuit::GROUND);
    EXPECT_TRUE(c.findNode("gnd") == Circuit::GROUND);

    auto* r1 = dynamic_cast<Resistor*>(c.findElement("R1"));
    EXPECT_TRUE(r1 != nullptr);
    if (r1) {
        EXPECT_TRUE(r1->name() == "R1");
        EXPECT_NEAR(r1->resistance(), 1000.0, 0.0);
        EXPECT_TRUE(r1->n1() == c.findNode("in"));
        EXPECT_TRUE(r1->n2() == c.findNode("out"));
    }
    auto* v1 = dynamic_cast<VoltageSource*>(c.findElement("v1"));
    EXPECT_TRUE(v1 != nullptr);
    if (v1) {
        EXPECT_NEAR(v1->voltage(), 10.0, 0.0);
        EXPECT_TRUE(v1->nMinus() == Circuit::GROUND);
    }
    auto* i1 = dynamic_cast<CurrentSource*>(c.findElement("I1"));
    EXPECT_TRUE(i1 != nullptr);
    if (i1) EXPECT_NEAR(i1->current(), 1e-3, 1e-18);
}

// 7. Malformed input gives a ParseError that names the line.
TEST(parser_errors_have_line_numbers) {
    auto expectLineError = [](const std::string& netlist, int line, const char* what) {
        try {
            parseNetlist(netlist);
            ::tf::reportFailure(__FILE__, __LINE__, std::string("no ParseError for: ") + what);
        } catch (const ParseError& e) {
            if (e.line() != line)
                ::tf::reportFailure(__FILE__, __LINE__,
                                    std::string(what) + ": wrong line, got " + e.what());
            if (std::string(e.what()).find("line " + std::to_string(line)) == std::string::npos)
                ::tf::reportFailure(__FILE__, __LINE__, std::string(what) + ": message lacks line number");
        }
    };
    expectLineError("V1 1 0 5\nR1 1 0\n", 2, "missing value");
    expectLineError("* c\n\nQ1 1 2 3\n", 3, "unknown element type");
    expectLineError("R1 1 0 0\n", 1, "zero resistance");
    expectLineError("R1 1 0 -5\n", 1, "negative resistance");
    expectLineError("R1 1 0 1k\nr1 1 0 2k\n", 2, "duplicate name (case-insensitive)");
    expectLineError("R1 1 0 1x2\n", 1, "bad number");
    expectLineError("R1 1 0 1k\n.tran 1n 1u\n", 2, "unsupported directive");
}
