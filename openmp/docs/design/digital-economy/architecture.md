# Architecture

## 1. Purpose and boundary

The BaitCoin reference model demonstrates a small, deterministic ledger kernel. It intentionally excludes networking, custody, token trading, market pricing, and consensus so its behavior can be reviewed and tested without infrastructure.

```text
┌────────────────────────────────────────────────────┐
│                    Public docs                     │
│  Deployment · Verification · Threat model          │
└────────────────────────┬───────────────────────────┘
                         │
┌────────────────────────▼───────────────────────────┐
│                 Ledger simulation                  │
│  Accounts · validation · transfers · replay        │
└────────────────────────┬───────────────────────────┘
                         │
┌────────────────────────▼───────────────────────────┐
│              Deterministic test suite              │
│  Balances · errors · overflow · replay equivalence │
└────────────────────────────────────────────────────┘
```

## 2. Components

| Component | Responsibility | Included |
|---|---|---|
| Account registry | Maps account identifiers to unsigned integer balances | Yes |
| Validation | Checks IDs, accounts, amounts, duplicates, funds, and overflow | Yes |
| Operation journal | Stores ordered account-opening and transfer operations | Yes |
| Replay engine | Rebuilds state from the ordered journal | Yes |
| Solana transaction submission | Sends or confirms blockchain transactions | No |
| Market or bonding-curve engine | Prices or swaps assets | No |
| Wallet or signer | Holds keys or signs real transactions | No |

## 3. Data model

### Account operation

```text
OpenAccount {
    transaction_id: account identifier
    from: account identifier
    to: account identifier
    amount: initial unsigned balance
}
```

### Transfer operation

```text
Transfer {
    transaction_id: globally unique identifier
    from: source account
    to: destination account
    amount: unsigned integer greater than zero
}
```

Using unsigned integers keeps arithmetic deterministic and avoids floating-point rounding differences.

## 4. Transfer lifecycle

```text
Input
  │
  ├─ 1. Validate transaction ID
  ├─ 2. Reject zero amount
  ├─ 3. Require both accounts
  ├─ 4. Require distinct source and destination
  ├─ 5. Check available balance
  ├─ 6. Check destination overflow
  │
  ├─ 7. Record transaction ID
  ├─ 8. Apply debit and credit atomically
  └─ 9. Append operation to journal
```

If validation fails at steps 1–6, no account balance, transaction ID set, or journal entry is changed.

## 5. Deterministic replay

The journal preserves insertion order. Replaying the journal from an empty ledger must produce:

- The same account balances
- The same number of operations
- The same transaction IDs
- The same operation ordering

This provides a small reproducibility guarantee useful for testing and documentation. It does not imply distributed consensus or on-chain finality.

## 6. Error behavior

| Condition | Result |
|---|---|
| Empty transaction ID | Validation error |
| Duplicate transaction ID | Validation error; no state change |
| Zero transfer amount | Validation error |
| Missing source or destination | Validation error |
| Source equals destination | Validation error |
| Amount exceeds source balance | Runtime error; no state change |
| Destination balance overflow | Runtime error; no state change |
| Duplicate account opening | Validation error |

## 7. Future layers

A production design would require separate, explicitly tested components for:

- Cryptographic authorization and key management
- On-chain account and mint mapping
- Confirmation and rollback policy
- RPC failure handling and idempotent submission
- Market pricing, slippage, and liquidity accounting
- Monitoring, audit export, and incident response

Those layers must not be inferred from the local simulator.
