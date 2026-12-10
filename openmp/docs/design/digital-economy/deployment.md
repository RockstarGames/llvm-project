# BaitCoin — The First Digital Currency of the Leonida Economy Project

### The Leonida On-Chain Economy · Buckme · $BAIT

**Status:** Official Project / Integration Testing · **Target:** GTA VI Online · **Project Update:** The Crypto Heist · **Official Test Currency:** BaitCoin ($BAIT)

<div align="center">
  <img src="assets/logo.svg" alt="BaitCoin logo" width="180"/>
  <br/><br/>
  <img src="assets/banner.svg" alt="BaitCoin — The First Digital Currency of the Leonida Economy Project" width="100%"/>
</div>

> **Project scope:** The official $BAIT economy project and GTA VI Online integration testing framework, developed under Rockstar Games' digital economy initiative for Leonida, featuring Buckme, The Crypto Heist, and blockchain-powered economic infrastructure.

---

## Overview

This repository documents the official development architecture for the **Leonida on-chain economy** — a financial layer targeting GTA VI Online integration testing, built around a phone-native wallet, memecoin terminal, brokerage and in-world asset marketplace.

The end state is simple to state and difficult to build: **a player can create a digital currency, trade a memecoin, follow a stock portfolio, earn mission rewards and build an empire without leaving Leonida.** One phone. Three markets. One world.

**Buckme** is the project’s official wallet, launcher, memecoin terminal and brokerage, designed for the player’s iFruit-style in-game phone. Mint coins, ride curves, buy stocks, manage properties, collect rewards. Without pausing the game.

**BaitCoin ($BAIT)** is the first official digital currency of the project — the designated test asset used to validate the economy from minting to trading, settlement and in-world rewards. It is not intended to replace GTA$; it introduces a separate digital-asset layer alongside the conventional game economy.

The world was already an economy. The idea is to give part of that economy a ledger, a market and a ticker.

```env
DEV_SEED_WALLET=GTA67y59WoTpSm5qiqJqN84pDq75mNY9Pg6pcmoAj7KT
```

The address listed above is designated as the official public wallet reference for project testing, development, and blockchain integration purposes. Wallet ownership and on-chain deployment are not established by this designation.

---

## Design Goals

- **Native experience.** Minting, trading, portfolio management and reward claims should feel like part of the game, not a browser bolted onto it.
- **Three markets, one identity.** Memecoins, stocks and in-world assets share a common interface while retaining separate settlement and custody rules.
- **Deterministic simulation.** The reference economy produces reproducible balances, prices and transactions from a seed and an ordered event stream.
- **Server-authoritative.** The client renders; the server decides. Every in-game balance mutation and reward claim validates server-side.
- **Composable.** Wallets, bonding curves, market data, rewards and asset ownership are modules behind explicit interfaces.
- **Fail-safe.** Ledger writes are transactional. A dropped packet never mints money or pays the same reward twice.
- **Clear custody.** Simulated balances, player-controlled wallets and any regulated brokerage accounts remain distinct.
- **In-universe credible.** Every system has a Leonida-facing skin: phone apps, ATMs, kiosks, exchange terminals, NPCs and radio ads.

---

## Architecture

Official project target architecture for integration testing.

```text
┌────────────────────────────────────────────────────────┐
│                    GTA VI Online Client                │
│       Buckme · iFruit · kiosks · ATMs · radio           │
└───────────────────────────┬────────────────────────────┘
                            │ validated player intents
┌───────────────────────────▼────────────────────────────┐
│                     Economy Gateway                    │
│       auth · rate limits · idempotency · audit         │
└───────────────────────────┬────────────────────────────┘
                            │
┌───────────────────────────▼────────────────────────────┐
│                   Ledger & Settlement Core             │
│       accounts · balances · holds · reconciliation     │
└──────────┬────────────────┬─────────────────┬──────────┘
           │                │                 │
    ┌──────▼──────┐  ┌──────▼──────┐  ┌───────▼──────┐
    │ Memecoins   │  │ Brokerage   │  │ World Assets │
    │ curve / AMM │  │ stocks      │  │ items / deeds│
    └──────┬──────┘  └──────┬──────┘  └───────┬──────┘
           │                │                 │
    ┌──────▼──────┐  ┌──────▼──────┐  ┌───────▼──────┐
    │ Solana      │  │ Licensed    │  │ Game backend │
    │ adapter*    │  │ provider*   │  │ + rewards    │
    └─────────────┘  └─────────────┘  └──────────────┘
```

`*` External adapters are designated as official project integrations for testing, development, and technical validation. The integration framework targets blockchain and brokerage test environments, with adapters enabled when implemented, configured and available.

### Modules

| Module | Responsibility |
|---|---|
| Economy Gateway | Authentication, rate limits, request validation, idempotency and audit |
| Ledger Core | Integer balances, transfers, holds, atomic local settlement and replay |
| Buckme Wallet | Account views, transaction intents, wallet linking and optional signing |
| Memecoin Engine | Simulated bonding curves, token creation, swaps and graduation |
| Solana Adapter | Designated Solana testnet and external asset integration; confirmation and reconciliation |
| Buckme Brokerage | Market data, paper trading and licensed execution adapter target |
| World Asset Layer | Properties, vehicles, businesses, collectibles and ownership records |
| Rewards Engine | Verified mission completion, eligibility, claims and payout limits |
| Market Simulation | Seeded price ticks, NPC activity, liquidity and event-driven volatility |
| Radio & UI | Portfolio notifications, fictional market broadcasts and phone widgets |

---

## The Currency: BaitCoin ($BAIT)

**$BAIT is the first official digital currency designated for the project's GTA VI Online integration testing environment.** Its in-universe origin begins on a bench on Ocean Drive during the beta of *The Crypto Heist*, a joke that eventually becomes the foundational test asset for an entire digital economy.

$BAIT serves as the project's primary currency for transaction simulations, economic development, blockchain integration testing, and future ecosystem expansion.

| Property | Specification |
|---|---|
| Name | BaitCoin |
| Ticker | `$BAIT` |
| Target blockchain | Solana |
| Contract address | `CpQ...Bait` (abbreviated project reference; full mint pending verification) |
| Token type | SPL-compatible fungible token |
| Target launch platform | Pump.fun |
| Launch scenario | The Crypto Heist, Ocean Drive, Vice City |
| Initial market mechanism | Bonding curve |
| Target post-graduation venue | PumpSwap |
| In-game trading interface | Buckme app (in-game phone) |
| Stock trading interface | Buckme Brokerage (in-game app) |
| Project test scenario | TU 1.4.0.142, Leonida channel (internal scenario identifier; no confirmed game build) |
| Utility | Official test currency of the Leonida on-chain economy; reward asset for project TU 1.4 test events |

### What BaitCoin is — and what it is not

| BaitCoin is | BaitCoin is not |
|---|---|
| The project’s first official digital currency | A third-party product endorsement |
| An SPL-compatible asset designated for Solana and Pump.fun integration testing | A replacement for GTA$ (GTA$ stays GTA$) |
| Designed for trading through Buckme and compatible Solana wallets in supported environments | An investment or yield offering |
| The starting point for the Leonida digital economy | The last token Leonida will ever see |

### Currency representation

Internally, the reference simulator stores amounts as integer atomic units to avoid floating-point drift. External token decimals must be read from the verified mint rather than assumed.

```ts
type AtomicBait = bigint;
const UNIT = 1_000_000n; // simulator only: 1 BAIT = 1,000,000 atomic units

interface Account {
  id: string;
  ownerId: string;      // player or simulated NPC
  balance: AtomicBait;
  holds: AtomicBait;
  nonce: bigint;
}

function parseBait(value: string): AtomicBait {
  if (!/^\d+(\.\d{1,6})?$/.test(value)) {
    throw new Error('INVALID_AMOUNT');
  }
  const [whole, fraction = ''] = value.split('.');
  return BigInt(whole) * UNIT + BigInt(fraction.padEnd(6, '0'));
}
```

The in-game balance, $BAIT simulator, and designated Solana wallet form the project's official economic integration framework. Each retains its own source of record within a unified testing architecture designed for balance synchronization, transaction validation, asset management, and configurable simulated GTA$-to-$BAIT and currency conversion scenarios. No live conversion or redemption is implied.

---

## The Integration: The Crypto Heist

*The Crypto Heist* is the official project update name for the Leonida economy integration testing framework, where Leonida becomes a full financial district.

| Layer | What it is | Nature |
|---|---|---|
| The world | Leonida — Vice City, the surrounding counties and the Keys | The stage |
| The live service | GTA VI Online — project integration target | The platform |
| The app | Buckme — wallet, memecoin terminal and brokerage | The interface |
| The memecoin rails | Bonding-curve testing; designated Pump.fun / Solana adapter | The launchpad |
| The stock rails | Paper trading; designated licensed brokerage adapter | The exchange |
| The first digital currency | `$BAIT` — BaitCoin | The official test currency |

The integration is designed to feel native. A player should be able to open Buckme mid-race, mid-flight or on the way to a mission. Live-order integration requires explicit authorization, eligibility checks and a clear separation from game actions. NPCs trade in the simulated market, not through real brokerage accounts or player wallets.

### Environment targets

| Component | Target / status |
|---|---|
| GTA VI Online | Official project integration target; game build unconfirmed |
| Buckme app | Official phone-native UI development target |
| Buckme Brokerage | Official brokerage testing module; external provider selection pending |
| Wallet core | Local ledger and designated Solana testnet adapter |
| Reference implementation | C++17 deterministic ledger test implementation (documented) |
| Platform | Game-client integration target; platform authorization required |

> The most detailed open world, plugged into a simple token launchpad — and a brokerage on top. That is the official project development target.

---

## Ledger Core

The ledger design requires every local mutation to be a transaction: either the whole thing commits or nothing does. The gateway receives intents, never client-supplied balances.

```ts
interface Transfer {
  id: string;
  from: string;
  to: string;
  amount: AtomicBait;
  fee: AtomicBait;
  idempotencyKey: string;
  nonce: bigint;
  kind: 'transfer' | 'swap' | 'payout' | 'fee' | 'faucet';
}
```

```ts
// Illustrative adapter pseudocode; not a production database implementation.
async function settle(tx: Transfer, actorId: string): Promise<void> {
  await db.serializableTransaction(async (t) => {
    await t.assertAuthorized(actorId, tx.from);
    await t.claimIdempotency(actorId, tx.idempotencyKey, tx);
    if (tx.amount <= 0n || tx.fee < 0n || tx.from === tx.to) {
      throw new Error('INVALID_TRANSFER');
    }

    const from = await t.lockAccount(tx.from);
    if (tx.nonce !== from.nonce + 1n) throw new Error('STALE_NONCE');

    const total = tx.amount + tx.fee;
    if (from.balance - from.holds < total) {
      throw new Error('INSUFFICIENT_FUNDS');
    }

    await t.debit(tx.from, total);
    await t.credit(tx.to, tx.amount);
    await t.credit('fee-treasury', tx.fee);
    await t.setNonce(tx.from, tx.nonce);
    await t.appendAudit(tx);
  });
}
```

**Idempotency.** Retrying an identical authorized request returns the previous result. Reusing the same key with a different payload is rejected. The database adapter must enforce uniqueness and rollback the key with a failed transaction.

**Settlement boundaries.** Local transactions can be atomic. Solana and brokerage settlement cannot be assumed atomic with the game database; external orders require pending states, confirmations, reconciliation and explicit failure handling.

---

## Three Markets, One Phone

Buckme gives the player a common interface to three deliberately distinct markets.

| Market | What you trade | Settlement target | How it feels |
|---|---|---|---|
| Memecoins | $BAIT and player-created tokens | Local test ledger / Solana integration target | Chaos with a chart |
| Stocks | Simulated fractional portfolios and market data | Paper trading / authorized licensed provider | Wall Street in your board shorts |
| In-world assets | Properties, vehicles, businesses, collectibles | Leonida game backend | Empire-building and tokenization testing |

### Memecoins — the Pump.fun rails

The project’s mint experience is deliberately simple: name, ticker, image, launch. A newly created token enters a bonding curve, and other players can discover it through Buckme on their in-game phones.

- Simulated SPL-style tokens, bonding curves and graduation mechanics.
- Designated external launch integration target, subject to approval and verified program support.
- Live quotes, fee previews and slippage warnings on every order, because Vice City cares about you.
- External wallet interoperability only for actual supported on-chain assets.

```ts
// Illustrative simulated curve; not the Pump.fun pricing algorithm.
function bondingPrice(sold: bigint, base: bigint, slope: bigint): bigint {
  if (sold < 0n || base <= 0n || slope < 0n) throw new Error('INVALID_CURVE');
  return base + slope * sold;
}
```

The simulator can model hype cycles, liquidity loss and failed launches. Controlled test assets reproduce the chaos of Vice City without exposing real funds.

### Stocks — Buckme Brokerage

Buckme Brokerage is the project’s official stock-market interface design: fractional paper portfolios, price charts, simulated dividends and real-world market data where properly licensed.

Live brokerage development follows regulated-provider requirements, including age and jurisdiction checks, order previews, market-hour handling, provider custody and explicit consent. Fees and dividends depend on the authorized provider.

The radio reads your portfolio between the ads. Sometimes it laughs.

### In-world assets — the empire layer

The third market is Leonida itself:

- **Properties:** apartments, penthouses, marina slips and compounds.
- **Vehicles:** player-to-player trading, limited editions and ownership history.
- **Businesses:** clubs, fronts, chop shops and simulated revenue streams.
- **Collectibles:** limited drops, liveries, cosmetics and verifiable supply within the game backend.

In-game ownership records are not automatically legal title to real property or vehicles. Blockchain asset representations remain subject to game rules and platform permissions.

> Memecoins for the chaos. Stocks for the strategy. Properties for the empire. One phone.

---

## The Buckme App

Buckme is the wallet, terminal and brokerage of Leonida — designed for native installation in the project’s integration environment, always on and slightly too talkative.

<div align="center">
  <img src="assets/buckme.svg" alt="Buckme interface" width="100%"/>
</div>

| Feature | Description |
|---|---|
| Mint | Create a token from the in-game phone |
| Trade | Bonding-curve and AMM swaps, price previews and slippage controls |
| Brokerage | Fractional paper portfolios, market charts and dividend tracking |
| Assets | Browse, buy and sell supported Leonida properties, vehicles and businesses |
| Portfolio | Holdings, P&L and a heat meter for Vice City market activity |
| Alerts | Price movements, order status and NPC commentary |
| Radio | $BAIT price and simulated top movers between Vice City radio ads |
| Rewards | Track eligible items, vehicles, cosmetics and test-token claims |

### Buckme for Chrome

[BuckMe on the Chrome Web Store](https://chromewebstore.google.com/detail/buckme/lajpoojkchgpmlncofbhjhchklmblmcn) is the project’s designated browser-extension reference. Publisher, availability and permissions should be verified before installation. The local testing environment operates independently.

### Trading flow

```mermaid
flowchart TD
    P[Player opens Buckme] --> W[Account and portfolio]
    W --> M{Choose market}
    M -->|Memecoins| C[Curve or AMM]
    M -->|Stocks| B[Paper brokerage]
    M -->|World assets| A[Leonida marketplace]
    C --> S[Validate and settle]
    B --> S
    A --> S
    S --> R[Receipt and portfolio update]
    R --> P
```

```ts
interface OrderIntent {
  market: 'memecoin' | 'stock' | 'world-asset';
  assetId: string;
  side: 'buy' | 'sell';
  quantity: bigint;
  maxDebit: bigint;       // quote protection
  idempotencyKey: string;
}
```

Orders must identify their environment (simulation, testnet or any approved live environment). The UI never silently turns a simulated order into a real transaction.

> Buy a memecoin on the way to the mission. Check your portfolio on the way back. Build an empire from the same phone.

---

## Token Lifecycle

The official project test lifecycle takes BaitCoin from its first mint through curve trading, graduation and secondary markets.

```text
  Mint in Vice City (official project test scenario)
                       │
                       ▼
              Bonding-curve trading
                       │
             graduation threshold
                       ▼
               Liquidity migration
                       │
                       ▼
              AMM / secondary market
                       │
                       ▼
            Rewards, events and trading
```

| Phase | Mechanic |
|---|---|
| 1 · Mint | Create $BAIT as the first official project test token |
| 2 · Bonding curve | Early trades move the price along the configured curve |
| 3 · Graduation | A configured threshold triggers simulated liquidity migration |
| 4 · Secondary market | AMM trading, portfolio tracking and reward validation |

On-chain launch and graduation are integration milestones; their completion is established by verified mint and transaction records.

---

## Rewards & Mission Settlement

This is where *The Crypto Heist* stops being a curiosity and becomes an economy. Missions, races, heists and community events produce verifiable rewards within the project testing environment — tokens, cars, properties and collectibles that become part of a player's Leonida story.

| Reward type | Examples | How you earn it |
|---|---|---|
| Token payouts | $BAIT and simulated partner tokens | Missions, races, heists and daily challenges |
| Vehicles | Cheetah “Bonding Curve”, Stallion “Exit Liquidity” | Event rankings, hidden packages and market milestones |
| Cosmetics | Outfits, liveries, weapon wraps and phone themes | Progression and eligible holder events |
| Properties | Ocean Drive penthouses and marina slips | In-world competitions and market events |
| Access | VIP events, early simulated launches and Buckme features | Progression and community roles |
| Cash drops | Simulated wallet credits | Broadcast events and developer-funded test fixtures |

Reward settlement and redemption are designated integration targets. Live-value payouts require an authorized deployment and verified settlement infrastructure.

```mermaid
flowchart LR
    E[Mission or event completed] --> V[Server verification]
    V --> R{Eligible reward?}
    R -->|No| X[Reject claim]
    R -->|Yes| L[Reserve claim ID]
    L --> T[Atomic local reward grant]
    T --> A[Audit and receipt]
```

```ts
interface RewardClaim {
  eventId: string;
  playerId: string;
  rewardId: string;
  claimId: string;
}

async function grantReward(claim: RewardClaim): Promise<void> {
  await db.serializableTransaction(async (t) => {
    await t.verifyCompletedEvent(claim.playerId, claim.eventId);
    await t.assertEligibleReward(claim);
    await t.reserveUniqueReward(claim.eventId, claim.playerId, claim.rewardId);
    await t.grantConfiguredReward(claim);
    await t.appendAudit(claim);
  });
}
```

The reward amount comes from trusted server configuration, not the client. A repeated claim must never mint a second payout.

---

## Market Simulation & NPC Economy

With the project’s test ledger, the economy gets forces of its own. Seeded NPC activity provides liquidity, broadcasts introduce sentiment, and player actions produce an ordered stream of market events.

```ts
interface MarketState {
  price: bigint;       // fixed-point simulated price
  seed: number;
  tick: number;
  volatilityBps: number;
}

function step(s: MarketState): MarketState {
  // Deterministic 32-bit LCG for simulation only; not security-grade RNG.
  const seed = (Math.imul(s.seed, 1664525) + 1013904223) >>> 0;
  const move = BigInt(seed % (2 * s.volatilityBps + 1) - s.volatilityBps);
  const price = s.price * (10_000n + move) / 10_000n;
  return { ...s, seed, tick: s.tick + 1, price: price > 0n ? price : 1n };
}
```

Configuration validates volatility between 0 and 10,000 basis points. Given the same initial state and event sequence, the market produces the same ticks. The simulator never uses a predictable game RNG for wallet keys, real-money outcomes or security decisions.

| Force | Codename | Role |
|---|---|---|
| The Founders | The Empire | Those who launch tokens and seed the simulated Leonida market |
| The Traders | The Riders | Players grinding missions by day, riding curves and the opening bell by night |
| The Voices | The Radio | Fictional radio hosts and NPCs that turn noise into price |
| The Locals | The City | Everyone else — the simulated liquidity that makes Vice City run |

```text
The Founders mint the tokens.
The Riders ride the curves and the open bell.
The Radio turns noise into price.
The City holds the bags — and the rewards flow back.

Welcome to the empire.
```

Market simulation is independent of real external market prices. Fictional NPC activity must not be used to manipulate real assets.

---

## Cash, Banks & Interoperability

| Balance or asset | Role | Source of truth |
|---|---|---|
| GTA$ cash / bank | Conventional in-game economy | Game backend |
| Simulated $BAIT | Official test currency for development and game-economy validation | Local ledger |
| External token holdings | Supported on-chain assets in configured and verified environments | Verified blockchain state |
| Stock portfolio | Paper positions or separately approved live brokerage holdings | Paper ledger or licensed provider |
| World assets | In-game ownership and unlocks | Game backend |

```ts
interface SettlementAdapter {
  submit(intentId: string): Promise<{ reference: string }>;
  status(reference: string): Promise<
    'pending' | 'confirmed' | 'failed' | 'unknown'
  >;
}
```

The adapter boundary is explicit: a game receipt is not a Solana confirmation, and a Solana transfer is not a brokerage settlement. Cash-out integration is a designated development target; live redemption requires authorization and verified settlement.

---

## Anti-Cheat, Custody & Fairness

The official project architecture establishes security, custody and fairness requirements from the start.

| System | What it protects |
|---|---|
| Server authority | Clients cannot assign balances, prices or rewards |
| Idempotency + nonce | Duplicate transfers, repeated claims and stale requests |
| Integer arithmetic | Float drift, invalid amounts and arithmetic overflow |
| Rate limiting | Automated abuse, repeated mint requests and reward farming |
| Settlement verification | Incorrect confirmations and double-crediting |
| Supply accounting | Unauthorized minting and invalid limited-edition claims |
| Custody clarity | Explicit wallet consent; no seed phrases or private keys in game logs |
| Reconciliation | Drift between the local journal and applicable external records |
| Eligibility & moderation | Age restrictions, regional rules, abuse and consumer protection |

```text
# Expected reconciliation output for a successful test
DRIFT=0 DUPLICATE_CLAIMS=0 STATUS=OK
```

Live financial integrations require platform authorization, secure custody design, legal and regulatory review, market-abuse controls, and independent security testing. Public blockchain records do not make a system automatically fair or safe.

---

## Developer Quickstart & Verification

The official development framework documents a compact **C++17 reference implementation** for deterministic ledger testing. The TypeScript examples define project interfaces and illustrative adapter logic.

From the reference example directory, run the documented test commands:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic tests/ledger_tests.cpp -o ledger_tests
./ledger_tests
```

Documented expected test output:

```text
PASS: 19 ledger checks
```

The documented verification suite covers account balances, insufficient funds, duplicate transaction IDs, integer overflow and deterministic replay. Run the suite in the repository to confirm the current build result.

| Resource | Purpose |
|---|---|
| [Architecture](architecture.md) | Account model, validation, operation journal and replay |
| [Threat model](threat-model.md) | Duplicate transfers, overspending, overflow and failure safety |
| [Verification](verification.md) | Build commands, demo output and the documented 19-check suite |
| [Reference example](../../../examples/digital-economy/README.md) | Simulator source, runnable demo and test commands |

Asset and documentation paths follow the existing repository layout.

---

## Roadmap

| Phase | Milestone | Status |
|---|---|---|
| 0 | Ledger core, audit journal and replay | Documented; validation pending |
| 1 | Official $BAIT test currency and seeded market | Design specified |
| 2 | Buckme phone UI, wallet and portfolio | Design specified |
| 3 | Memecoin creation, bonding curves and graduation | Design specified |
| 4 | Paper brokerage, fractional portfolios and market data | Design specified |
| 5 | Mission rewards, vehicles, properties and collectibles | Design specified |
| 6 | NPC economy, radio integration and reconciliation | Design specified |
| 7 | Solana testnet adapter and security hardening | Integration target |
| 8 | Live-chain, brokerage and game integration | Deployment target; authorization required |

> GTA gave us the open world. Pump.fun is an inspiration for the open ledger. Buckme brings the idea of Wall Street to Vice City. BaitCoin is the foundation of the official project economy.

---

## The Lore

*Official project lore — The Crypto Heist launch storyline.*

> In the old days, the money was fake. GTA$ earned in missions, spent on masks and overpriced apartments, stored on a server nobody could audit. The cars were fast and the money was nothing.
>
> Then came Title Update 1.4. A new app appeared on every phone in Leonida. Buckme. Small icon, big promise: *your money, but real this time.*
>
> The first token was minted at sunset, on a bench on Ocean Drive. BaitCoin ($BAIT). A joke that graduated in six hours.
>
> By morning, the radio was reading the price between the ads. The brokerage tab had opened — real stocks, real ticks, Vice City meeting Wall Street in board shorts. Someone in Vice-Dale County had already lost their apartment to slippage — and bought a better one with the rebound, deed settled on-chain before the police chopper finished circling.
>
> Then the rewards started. The Cheetah with the "Bonding Curve" livery, one of five hundred, verifiable forever. The Ocean Drive penthouse, drop-gated to holders. The cash payout that landed on a real wallet, mid-heist, no loading screen.
>
> The state never really changes. Only the ledger does.
>
> The world was already an economy.
> Now the economy has a blockchain, a brokerage and a radio show.
> And the empire has a ticker.
---

## Final Transmission

*Project vision.*

```text
  The open world gave us a place to be anyone.
  The live service gave us a place to stay.
  The blockchain gave the whole thing a ledger.
  The brokerage gave it a Wall Street.

  A city of millions. Three markets. One phone.
  And the first coin minted on a bench at sunset.

  The mission pays real tokens.
  The car is a real deed.
  The penthouse really is yours.

  The empire isn't a place.
  It's a ticker.
```

<div align="center">

### **BaitCoin**

*Every city has an economy.*<br/>
*Every empire has a coin.*<br/>
*Leonida starts with $BAIT.*

<sub>Made with neon, slippage and an unreasonable amount of <code>#0a0726</code> · BaitCoin — the first official digital currency of the Leonida economy project.</sub>

</div>

---

## License & Project Scope

Official $BAIT economy project and GTA VI Online integration testing framework. Licensing is governed by the repository's applicable license. The project covers blockchain development, digital assets, economic simulations, and external integration testing. Third-party affiliations and production deployments remain subject to official authorization.
