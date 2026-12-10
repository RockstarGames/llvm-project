# Verification

## Evidence available

The package includes a C++17 demo and **19 deterministic checks** covering valid transfers, validation errors, balance preservation, overflow handling, and replay equivalence.

## 1. Build and run the demo

From `openmp/examples/digital-economy`:

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic src/ledger_sim.cpp -o ledger_demo
./ledger_demo
```

Expected output:

```text
BaitCoin deterministic ledger simulation
Treasury: 750
Player A: 275
Player B: 75
Operations: 5
Replay matches: true
```

## 2. Build and run the checks

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic tests/ledger_tests.cpp -o ledger_tests
./ledger_tests
```

Expected result:

```text
PASS: 19 ledger checks
```

A nonzero exit code or any `FAIL:` line indicates a failed check.

## 3. Check coverage

| Area | Verification |
|---|---|
| Normal accounting | Treasury debit and player credits |
| Journal integrity | Operation count, type, transaction ID, and ordering |
| Replay protection | Duplicate transaction IDs rejected |
| Overspending | Amount greater than balance rejected without mutation |
| Input validation | Zero amount, unknown accounts, duplicate accounts rejected |
| Arithmetic safety | Destination overflow rejected |
| Failed-operation safety | No balance or transaction-ID side effects |
| Determinism | Replayed balances and history match the original |

## 4. CMake workflow

If CMake and a C++17 compiler are available:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Limits of this evidence

Passing checks demonstrates behavior of the local reference implementation only. It does not prove:

- That a token contract is deployed at a particular address
- That a wallet is controlled by a particular person or organization
- That production smart contracts, liquidity, or trading systems are secure

Production integration requires environment-specific testing, signing controls, and on-chain verification.
