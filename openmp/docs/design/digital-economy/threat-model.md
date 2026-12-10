# Threat Model

## Security objective

Prevent malformed or repeated operations from creating unintended balances, and make every accepted operation reproducible from the journal.

## Trust boundaries

| Boundary | Assumption |
|---|---|
| Caller → simulator | Input may be malformed, duplicated, or adversarial |
| Simulator → account state | Only validated operations may mutate balances |
| Journal → replay | Operation order is preserved and contains no external timestamps |
| Documentation → reader | Deployment claims must be distinguished from simulation evidence |

## Threats and controls

### T1 — Duplicate reward or transaction

**Risk:** Reusing an ID applies the same transfer more than once.

**Control:** A transaction-ID set rejects duplicates before balances change.

**Test:** The suite submits `reward-1` twice and checks both the exception and unchanged treasury balance.

### T2 — Overspending

**Risk:** A source transfers more than its available balance.

**Control:** The source balance is checked before mutation.

**Test:** Bob attempts to spend 76 units from a 75-unit balance.

### T3 — Missing or invalid accounts

**Risk:** Funds are created from unknown accounts or sent to unknown destinations.

**Control:** Both accounts must already exist; empty IDs and duplicate account creation are rejected.

### T4 — Integer overflow

**Risk:** A destination balance wraps around after a large credit.

**Control:** `UINT64_MAX - amount` is checked before addition.

**Test:** A destination initialized at `UINT64_MAX` receives one unit and the operation fails.

### T5 — Partial mutation after rejected input

**Risk:** A failed operation consumes an ID or changes only one side of a transfer.

**Control:** All validation precedes transaction-ID insertion and balance mutation.

### T6 — Nondeterministic replay

**Risk:** Replaying identical input produces a different account state.

**Control:** Ordered operations and integer arithmetic avoid time, randomness, and network dependencies.

**Test:** The replayed ledger is compared for balances, operation count, ID content, and operation order.

## Out-of-scope threats

The reference simulator does **not** claim to mitigate:

- Private-key theft or seed-phrase phishing
- Malicious browser extensions or RPC providers
- Smart-contract authority misuse
- Bonding-curve manipulation or liquidity withdrawal
- Consensus reorganization or chain outages
- Front-running, sandwich attacks, or transaction-ordering exploitation

Production deployment requires separate controls and review for each area.

## Wallet and disclosure controls

- Keep the public development wallet separate from signing infrastructure.
- Private keys and seed phrases must never be committed to this repository.
- Use the project's documented address conventions when reviewing deployment transactions.
