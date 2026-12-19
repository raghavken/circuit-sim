# CircuitSim

A SPICE-style circuit simulator written from scratch in C++17.

**Milestone 1:** DC operating point of linear circuits (R, V, I) using Modified
Nodal Analysis (MNA) and a hand-written LU solver.

## Build and run

```sh
cmake -S . -B build              # configure (once, or after editing CMakeLists.txt)
cmake --build build              # compile
ctest --test-dir build --output-on-failure   # run tests by group (lu / parser / dc)
./build/circuitsim_tests         # run all tests with per-test output
./build/circuitsim_tests dc_     # run only tests whose name starts with "dc_"
./build/circuitsim examples/divider.cir
```

## Your TODO list (do them in this order)

Every `.cpp` is a stub that throws "not implemented". The headers define the
interfaces and the tests are written against them, so you can start with all
tests failing and turn them green one group at a time.

| # | File | What | Tests that turn green |
|---|------|------|-----------------------|
| 1 | `src/solver/Matrix.cpp` | storage, access, row swap, products | (needed by everything) |
| 2 | `src/solver/LUSolver.cpp` | `factor()` + `solve()`: LU with partial pivoting, `L()`/`U()` | `lu_*` |
| 3 | `src/circuit/Circuit.cpp` | node name ↔ index map, element ownership | |
| 4 | `src/netlist/Parser.cpp` | `parseValue()`, `parseNetlist()` | `parser_*` |
| 5 | `src/analysis/MNASystem.cpp` | A, b storage; `addA`/`addB` skip ground | |
| 6 | `src/elements/Resistor.cpp` | `stamp()` | |
| 7 | `src/elements/CurrentSource.cpp` | `stamp()` | |
| 8 | `src/elements/VoltageSource.cpp` | `stamp()` (adds an extra unknown) | |
| 9 | `src/analysis/DCAnalysis.cpp` | `run()`, `makeResult()`, result lookups | `dc_*` |
| 10 | `src/main.cpp` | command-line program | (manual: run the examples) |

Each TODO has a comment block explaining the idea without giving away the
code. The element constructors are already written (they just store their
arguments). Once everything passes:

```
$ ./build/circuitsim examples/divider.cir
DC operating point
  V(1) = 10.000000
  V(2) = 5.000000
  I(V1) = -5.000000e-03
```

## How MNA works (short version)

Unknowns: `x = [node voltages..., voltage-source currents...]`. Ground is node
`-1` and isn't an unknown.

* **Rows 0..N-1** are KCL at each node: *currents leaving through elements =
  currents injected by sources*.
* **Rows N..N+M-1** are one extra equation per voltage source: `v+ - v- = V`.

Each element *stamps* a few entries into `A` and `b`. `MNASystem::addA/addB`
silently drop anything that touches ground, so stamps don't need special cases.

Sign conventions (same as SPICE):
* `V1 n+ n- val`: the branch current flows from n+ through the source to n-.
  A source delivering power reads **negative**.
* `I1 n+ n- val`: current flows from n+ through the source and out into n-, so
  `I1 0 1 1m` pushes 1 mA *into* node 1.

## Netlist format

```
* comment              ; inline comment
R<name> n1 n2 value
V<name> n+ n- [DC] value
I<name> n+ n- [DC] value
.end
```
Case-insensitive. Nodes can be any name; `0` and `gnd` are ground. Values take
suffixes `f p n u m k meg g t`. Watch out: `1M` is **milli** and `1F` is
**femto** (classic SPICE). Unlike SPICE, the first line is *not* a title.

## CMake in 5 minutes

CMake doesn't compile anything itself. It *generates* a build system (Makefiles
by default) from `CMakeLists.txt`, and that build system runs the compiler.

* `cmake -S . -B build` means "source is `.`, put generated stuff in `build/`".
  All build output lives in `build/`, so `rm -rf build` is a full clean.
* `cmake --build build` runs the generated build. It only recompiles files
  that changed.
* In `CMakeLists.txt`:
  * `add_library(circuitsim_core STATIC ...)` compiles all the simulator code
    into one library.
  * `add_executable(circuitsim src/main.cpp)` builds the program, and
    `target_link_libraries(... circuitsim_core)` links in the library.
  * `target_include_directories(circuitsim_core PUBLIC src)` is why
    `#include "solver/Matrix.h"` works everywhere.
  * `add_test(...)` registers test commands, which `ctest` then runs.
* **Adding a new .cpp file** (e.g. `Capacitor.cpp` in milestone 2): add it to the
  `add_library` list and rebuild. CMake re-configures itself automatically.
* Release build: `cmake -S . -B build-rel -DCMAKE_BUILD_TYPE=Release`.
* Editor support: `build/compile_commands.json` is generated for clangd / VS Code.

## Layout

```
src/solver/     Matrix, LUSolver          linear algebra
src/elements/   Element + R, V, I         each knows its own stamp
src/circuit/    Circuit                   node names <-> indices, owns elements
src/analysis/   MNASystem, DCAnalysis     assembles and solves Ax = b
src/netlist/    Parser                    text -> Circuit
tests/          tiny test harness + tests for each layer
```

## Next: Milestone 2 (transient)

Capacitor and inductor companion models (backward Euler, then trapezoidal), a
time-stepping loop that writes CSV, and tests against the analytic RC charging
curve `v(t) = V(1 - e^{-t/RC})`.
