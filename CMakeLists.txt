# ---------------------------------------------------------------------------
# CircuitSim build script. See README.md ("CMake in 5 minutes") for a primer.
# ---------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.16)
project(CircuitSim LANGUAGES CXX)

# Use plain C++17 everywhere.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write build/compile_commands.json so editors (clangd, VS Code) understand the project.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to a Debug build (symbols, no optimisation) when none is specified.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# --- Core library: everything except main() -------------------------------
# The app and the tests both link against this, so the code is compiled once.
add_library(circuitsim_core STATIC
    src/solver/Matrix.cpp
    src/solver/LUSolver.cpp
    src/circuit/Circuit.cpp
    src/elements/Resistor.cpp
    src/elements/VoltageSource.cpp
    src/elements/CurrentSource.cpp
    src/analysis/MNASystem.cpp
    src/analysis/DCAnalysis.cpp
    src/netlist/Parser.cpp
)
# PUBLIC means anything that links circuitsim_core also gets these settings,
# so  #include "solver/Matrix.h"  works from tests/ too.
target_include_directories(circuitsim_core PUBLIC src)
target_compile_options(circuitsim_core PUBLIC -Wall -Wextra -Wpedantic)

# --- Command-line app ------------------------------------------------------
add_executable(circuitsim src/main.cpp)
target_link_libraries(circuitsim PRIVATE circuitsim_core)

# --- Tests -----------------------------------------------------------------
enable_testing()
add_executable(circuitsim_tests
    tests/test_main.cpp
    tests/test_lu.cpp
    tests/test_parser.cpp
    tests/test_dc.cpp
)
target_link_libraries(circuitsim_tests PRIVATE circuitsim_core)

# Register each test group separately with CTest so you can see which
# groups pass. The argument is a name-prefix filter (see tests/TestFramework.h).
add_test(NAME lu     COMMAND circuitsim_tests lu_)
add_test(NAME parser COMMAND circuitsim_tests parser_)
add_test(NAME dc     COMMAND circuitsim_tests dc_)
