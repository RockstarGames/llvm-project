# BaitCoin Ledger Simulation

A dependency-free C++17 example implementing a small deterministic account ledger. It is intended for design review and local verification—not production blockchain use.

## Files

```text
src/ledger_sim.hpp    Account validation, journal, and replay logic
src/ledger_sim.cpp    Runnable demonstration
tests/ledger_tests.cpp 19 invariant and error-path checks
CMakeLists.txt        Optional CMake build
```

## Run the demo

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic src/ledger_sim.cpp -o ledger_demo
./ledger_demo
```

The demo opens three accounts, applies two transfers, replays the journal, and prints the resulting balances.

## Run the tests

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic tests/ledger_tests.cpp -o ledger_tests
./ledger_tests
```

Expected:

```text
PASS: 19 ledger checks
```

## CMake

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Library example

```cpp
#include "src/ledger_sim.hpp"

baitcoin::Ledger ledger;
ledger.open_account("treasury", 1000);
ledger.open_account("player", 0);
ledger.transfer("reward-1", "treasury", "player", 100);

auto replayed = baitcoin::Ledger::replay(ledger.history());
```

## Limitations

- No wallet, signer, RPC, or blockchain interaction
- No consensus, token trading, pricing, or liquidity logic
- No production persistence or concurrency model
- Experimental design and simulation package; not a production network

See `openmp/docs/design/digital-economy/verification.md` for expected output and verification scope.
