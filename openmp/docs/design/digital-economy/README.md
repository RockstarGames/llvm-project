<div align="center">
  <img src="assets/logo.svg" alt="BaitCoin logo" width="160"/>
  <br/><br/>
  <img src="assets/banner.svg" alt="BaitCoin — deterministic digital economy design" width="100%"/>
</div>

# BaitCoin Digital Economy

**A readable design package and deterministic C++17 reference simulation for the Rockstar Games digital economy initiative.**

> **Project status:** Design and local reference implementation  
> **Scope:** Account balances, atomic transfers, replay protection, and deterministic verification  
> **Design owner:** Rockstar Games — Digital Economy Systems

---

## Public project details

| Field | Value |
|---|---|
| **Token name** | **BaitCoin** |
| **Ticker** | **`$BAIT`** |
| **Network** | **Solana** |
| **Contract / mint** | **`CpQ...Bait`** |
| **Public test / dev wallet** | **`GTA67y59WoTpSm5qiqJqN84pDq75mNY9Pg6pcmoAj7KT`** |
| **Reference implementation** | C++17, no external libraries |

> **Deployment reference:** Contract and development-wallet details are consolidated in [deployment.md](deployment.md).

---

## Start here

| Document | What you’ll find |
|---|---|
| **[Architecture](architecture.md)** | Components, account model, transaction flow, and replay behavior |
| **[Threat model](threat-model.md)** | Duplicate IDs, overspending, overflow, replay, and operational controls |
| **[Verification](verification.md)** | Exact test commands and expected results |
| **[Deployment](deployment.md)** | Public token, wallet, extension, and disclosure details |
| **[Reference example](../../../examples/digital-economy/README.md)** | Build and run the C++17 simulator |

### Quick verification

From `openmp/examples/digital-economy`:

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic src/ledger_sim.cpp -o ledger_demo
./ledger_demo

clang++ -std=c++17 -Wall -Wextra -pedantic tests/ledger_tests.cpp -o ledger_tests
./ledger_tests
```

Expected test result:

```text
PASS: 19 ledger checks
```

## What the simulator proves

- Accounts cannot receive funds from nonexistent sources.
- Transfers reject zero amounts, missing accounts, and insufficient balances.
- A transaction ID cannot be reused to apply a reward twice.
- Failed validation does not mutate balances or consume a transaction ID.
- Balance overflow is detected before mutation.
- Replaying the same ordered operations produces the same balances and history.

## What it does not prove

- This is **not a blockchain, consensus protocol, wallet, or production trading system**.
- It does not implement Solana transaction signing, account ownership proofs, or on-chain settlement.
- It does not demonstrate token liquidity, price, rewards, or market performance.
- It does not replace a smart-contract audit or production key-management review.

## Design principles

1. **Readable first.** Public identifiers and behavior are easy to locate.
2. **Deterministic by default.** The same operations produce the same result on every run.
3. **Validate before mutation.** Invalid operations leave state untouched.
4. **Explicit limitations.** Simulation evidence is separated from production claims.
5. **Verifiable artifacts.** Source, examples, tests, and deployment information remain linked.

## Repository layout

```text
openmp/docs/design/digital-economy/
├── README.md
├── architecture.md
├── threat-model.md
├── verification.md
├── deployment.md
└── assets/banner.svg

openmp/examples/digital-economy/
├── CMakeLists.txt
├── README.md
├── src/ledger_sim.hpp
├── src/ledger_sim.cpp
└── tests/ledger_tests.cpp
```

## Project identity

BaitCoin (`$BAIT`) is documented as part of the Rockstar Games digital economy design and simulation materials.
