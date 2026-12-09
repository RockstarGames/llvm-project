# DacityCoin (DCTY) — On-Chain Economy

**Status:** Design / Pre-Implementation · **Target:** Dacity ecosystem · **Currency:** DacityCoin ($DCTY)

---

## Overview

This repository holds the design and reference scaffolding for the DacityCoin economy layer. The end state is simple to state and annoying to build: **DacityCoin becomes the native currency of the economy**, and every system that touches money — cash, banks, businesses, markets, kiosks, games, treasuries and player tokens — speaks $DCTY natively.

We are not bolting a token onto an existing economy. We are rebuilding the money layer so that the native unit of account, unit of exchange and store of value is DacityCoin, and making the rest of the ecosystem (cash, banks, NPCs, menus, missions) interoperate with it.

```env
DCTY_CONTRACT_ADDRESS=5pSsukDBB5ksmoqyzTtmjupUo3YCoGA5HTww9Vagpump
```

---

## Design Goals

- **Native first.** $DCTY is the default money type across the economy. Cash and bank accounts become *interfaces* onto $DCTY, not parallel units.
- **Deterministic simulation.** Every price, balance and transaction is reproducible from a seed. No wall-clock dependence in the economy core.
- **Server-authoritative.** The client renders; the server decides. Every balance mutation validates server-side.
- **Composable.** Swaps, faucets, memecoins, gambling, laundering and mining are modules behind a single ledger interface.
- **Fail-safe.** Ledger writes are transactional. A dropped packet never mints money.
- **Credible.** Every system has a user-facing skin: kiosks, ATMs, terminals, phone apps, market screens.

---

## Architecture

```
┌───────────────────────────────────────────────┐
│                  Dacity Client                    │
│  phone app · ATMs · kiosks · exchange terminals   │
└───────────────────────┬───────────────────────────┘
                        │  RPC (validated)
┌───────────────────────▼───────────────────────────┐
│                  Economy Gateway                    │
│  rate limits · idempotency keys · auth · audit log   │
└───────────────────────┬───────────────────────────┘
                        │
┌───────────────────────▼───────────────────────────┐
│                    Ledger Core                      │
│  accounts · transfers · holds · settlements         │
│  ── deterministic, transactional, seeded ──         │
└───────┬───────────┬───────────┬───────────┬─────────┘
        │           │           │           │
   ┌────▼───┐  ┌────▼───┐  ┌────▼───┐  ┌────▼────┐
   │ Markets│  │ Meme    │  │ Gambling│  │ Mining  │
   │ (DCM)  │  │ Coins   │  │  & RNG  │  │ & Fees  │
   └────────┘  └─────────┘  └─────────┘  └─────────┘
```

### Modules

| Module         | Responsibility                                              |
|----------------|-------------------------------------------------------------|
| Ledger Core    | Accounts, balances, transfers, holds, atomic settlement     |
| Economy Gateway| Auth, rate limiting, idempotency, audit trail               |
| Markets (DCM)  | Order book, price ticks, liquidity, swaps                   |
| Meme Coins     | Player-deployed tokens, bonding curves, rug-pull dynamics   |
| Gambling & RNG | Provably-seeded games, house edge, payout tables            |
| Mining & Fees  | Faucets, sinks, transaction fees, supply control            |

---

## The Currency: DacityCoin ($DCTY)

$DCTY is the **native unit**. Internally it is stored as an integer to avoid float drift.

```ts
// Amounts are integers in "micro-DCTY" (1 $DCTY = 1_000_000 µDCTY)
type MicroDcty = bigint;

interface Account {
  id: string;            // server-assigned
  ownerId: string;       // player id or NPC entity
  balance: MicroDcty;
  holds: MicroDcty;      // reserved for pending settlements
  nonce: number;         // monotonic, replay protection
}
```

**Conversion layer.** Cash and bank balances are *views* onto $DCTY at fixed, audited exchange points. There is exactly one source of truth: the ledger.

```ts
const UNIT = 1_000_000n; // µDCTY per $DCTY

function toMicro(dcty: number): bigint {
  return BigInt(Math.round(dcty * Number(UNIT)));
}
```

---

## Ledger Core

Every mutation is a **transaction**: either the whole thing commits or nothing does.

```ts
interface Tx {
  id: string;            // uuid
  from: string;
  to: string;
  amount: MicroDcty;
  fee: MicroDcty;
  idempotencyKey: string;
  nonce: number;
  kind: 'transfer' | 'swap' | 'payout' | 'fee' | 'faucet';
}
```

```ts
async function settle(tx: Tx): Promise<void> {
  await db.transaction(async (t) => {
    const from = await t.account(tx.from);
    const to   = await t.account(tx.to);

    // replay protection
    if (tx.nonce <= from.nonce) throw new Error('STALE_NONCE');

    const total = tx.amount + tx.fee;
    if (from.balance < total) throw new Error('INSUFFICIENT_FUNDS');

    from.balance -= total;
    to.balance   += tx.amount;

    from.nonce = tx.nonce;
    await t.save(from, to);

    // audit trail — append-only
    await t.appendAudit(tx);
  });
}
```

**Idempotency.** Clients resend on timeout; the gateway dedupes on `idempotencyKey` so a retried transfer never double-spends.

---

## Dacity Markets (DCM)

A server-side order book with seeded price ticks. Deterministic: given the same seed and player actions, the market produces the same prices.

```ts
function nextTick(price: number, seed: number, vol: number): number {
  const rng = mulberry32(seed);
  const drift = (rng() - 0.5) * 2;      // [-1, 1]
  const noise = drift * vol;
  return Math.max(0.01, price * (1 + noise));
}
```

- **Order book:** price-time priority, partial fills supported.
- **Liquidity:** seeded NPC makers keep markets deep enough to trade, shallow enough to manipulate.
- **Settlement:** swaps settle atomically against the ledger; no intermediate states observable.

---

## Player-Created Memecoins

Players deploy their own tokens on top of $DCTY. Bonding curve, no presale, instant listing.

```ts
function bondingPrice(sold: number, curve: number): number {
  return curve * sold * sold + 1; // quadratic, starts near zero
}
```

- Rug-pull dynamics are *allowed*, not punished: the economy has consequences.
- Every memecoin is backed by $DCTY liquidity pools. Pools can be drained; that's the point.

---

## Gambling & RNG

Provably-seeded games. Server publishes a commitment per round; payout tables enforce the house edge.

```ts
function roll(seed: number, nonce: number): number {
  const h = xmur3(`${seed}:${nonce}`);
  return h() / 0xffffffff; // [0, 1)
}
```

---

## Mining, Faucets & Sinks

Supply is controlled. Faucets mint, sinks burn, fees recycle.

```ts
// faucet cap per account per epoch, prevents inflation abuse
const FAUCET_CAP = toMicro(50);

function faucet(acct: Account, claimed: MicroDcty): MicroDcty {
  const grant = FAUCET_CAP - claimed;
  return grant > 0n ? grant : 0n;
}
```

---

## Price Simulation Model

```ts
interface MarketState {
  price: number;
  seed: number;
  volatility: number;
}

function step(s: MarketState): MarketState {
  return {
    ...s,
    price: nextTick(s.price, s.seed++, s.volatility),
  };
}
```

Tick cadence, volatility and liquidity are tunable per market. All ticks persist so players can't rewind the market.

---

## Cash, Banks & Interop

- **Cash** = instant, untraceable, physical. A view onto $DCTY, converted at kiosks/ATMs.
- **Banks** = slow, auditable, insured. Ledger accounts with settlement delays.
- **$DCTY** = native default. Everything else is an adapter.

```ts
interface MoneyAdapter {
  deposit(playerId: string, amount: MicroDcty): Promise<void>;
  withdraw(playerId: string, amount: MicroDcty): Promise<void>;
}
```

---

## Architecture & Anti-Cheat

- **Server-authoritative.** Client never sends balances, only intents.
- **Deterministic core.** Economy functions are pure where possible; seeded RNG only.
- **Rate limits + idempotency** at the gateway; audit log is append-only.
- **Reconciliation job** re-derives balances from the audit log and flags drift.

```bash
# nightly reconciliation
$ economy reconcile --from-audit --strict
DRIFT=0 ACCOUNTS=184213 OK
```

---

## Developer Quickstart

```bash
git clone <repo> dacitycoin-economy
cd dacitycoin-economy
cp .env.example .env
# set DCTY_CONTRACT_ADDRESS (the DCTY token CA) in .env
npm install
npm run sim -- --seed 1337 --ticks 1000
```

```env
DCTY_CONTRACT_ADDRESS=5pSsukDBB5ksmoqyzTtmjupUo3YCoGA5HTww9Vagpump
```

---

## Roadmap

| Phase | Milestone | Status |
|-------|-----------|--------|
| 0 | Ledger core + audit log | design |
| 1 | $DCTY as native currency across menus/UI | design |
| 2 | Kiosks, ATMs, cash/bank adapters | design |
| 3 | DCM order book + seeded ticks | design |
| 4 | Player memecoins + bonding curves | design |
| 5 | Gambling + provably-seeded RNG | design |
| 6 | Mining, faucets, sinks, fees | design |
| 7 | Full reconciliation + hardening | design |

---

## License

Simulation, MIT-style. $DCTY is a community token; no guaranteed value, no real-chain promises. Not financial advice.
