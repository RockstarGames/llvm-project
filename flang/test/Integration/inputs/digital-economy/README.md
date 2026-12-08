# $DB — Digital Buck

### In-Universe Crypto Economy for GTA Online

### Official Design Proposal · Rockstar Games · Coming Soon

<div align="center">

<img src="assets/banner.svg" alt="Digital Buck — Crypto Economy for Leonida" width="100%"/>

</div>

Digital Buck ($DB) is the digital currency of Leonida. A volatile, satirical, fully simulated crypto ecosystem, coming soon to GTA Online — designed as the third pillar of the state's economy, alongside cash and banks. This document covers the proposed mechanics: on-chain-style trading, player-created memecoins, gambling, laundering, mining, and market manipulation.

**Test wallet (development environment only):**

GTA6nr9VmsfoKzuni6kJhRaiXCx2e9PoUyrYsemghsci

This is the seed wallet for the current economy simulation tests. It holds simulated $DB balances used to validate swap flows, faucet caps, and market-tick determinism. No real value, no real chain: the address only has the shape of a real one for in-universe atmosphere.

---

## Table of Contents

1. [Overview](#1-overview)
2. [Core Token: $DB](#2-core-token-db)
3. [The Leonida Exchange (LDX)](#3-the-leonida-exchange-ldx)
4. [Player-Created Memecoins](#4-player-created-memecoins)
5. [Online Gambling in Leonida](#5-online-gambling-in-leonida)
6. [Wallet, Kiosks & the Parallel Economy](#6-wallet-kiosks--the-parallel-economy)
7. [Mining, Laundering & Market Crime](#7-mining-laundering--market-crime)
8. [Price Simulation Model](#8-price-simulation-model)
9. [Architecture & Anti-Cheat](#9-architecture--anti-cheat)
10. [Roadmap](#10-roadmap)
11. [License](#11-license)

---

## 1. Overview

Digital Buck is the in-universe native token of Leonida: a fully simulated, high-volatility digital asset that players can earn, trade, spend, gamble, launder and manipulate — all inside GTA Online. It is not a real cryptocurrency; it is a game system dressed as one, built to make the deeper economy of the state feel alive, risky and ridiculous in equal measure.

$DB sits as the third pillar of the Leonida economy:

- **Cash** — instant, untraceable, physical. The currency of the street.
- **Banks** — slow, auditable, insured. The currency of the establishment.
- **$DB** — volatile, pseudonymous, unregulated. The currency of the idiots who think they're early.

The design goal is *liquidity with consequences*: every token minted, dumped, laundered or rug-pulled should ripple into prices, NPC chatter, kiosk menus and the broader economy — enough that players feel the market breathe, not so much that it breaks the game.

---

## 2. Core Token: $DB

**Ticker:** $DB
**Name:** Digital Buck
**Supply:** dynamic, faucet-gated, capped by protocol, uncapped by conviction
**Decimals:** 6
**Consensus:** proof-of-vibe

$DB is minted through gameplay, not purchased from a storefront. Sources include:

- **Faucet activities** — side jobs, races, deliveries and heists pay out in $DB at a protocol-defined rate.
- **Staking** — park $DB in a lockup contract for a fixed term to earn emission rewards. Early unstake = penalty + reputation hit.
- **Airdrops** — timed, city-wide events (e.g. a marketing stunt in Vice Beach) that distribute $DB to players present at the drop zone.
- **LP rewards** — provide liquidity to LDX pairs and earn a cut of swap fees.

Burning is just as important as minting. $DB is destroyed by:

- **Kiosk fees** — every on-chain purchase burns a small percentage.
- **Failed transactions** — gas burned regardless of outcome.
- **Rug-pull events** — creator liquidity pulled from a memecoin is partially burned on exit.
- **Protocol deflation** — if supply exceeds a soft ceiling, the faucet throttles and a portion of fees burns automatically.

The result is a token whose price is meant to lurch, not glide. Big play sessions inflate supply; coordinated burn events tighten it. Players who watch the chart get an edge; players who don't, get liquidated.

---

## 3. The Leonida Exchange (LDX)

LDX is the in-game decentralized exchange: a single, stylized trading floor accessible from any phone in Leonida, rendered as a satirical mix of a stock ticker, a sportsbook and a pawn shop.

Core features:

- **Order book + AMM hybrid** — limit orders for the patient, automated market maker for everyone else. Slippage is real and displayed.
- **Swap pairs** — $DB pairs against cash, against other in-game assets, and against player-created memecoins.
- **Price discovery** — every trade moves the price. A whale dumping $DB crashes the chart for everyone in the lobby.
- **Fee tiers** — low-fee trades settle slowly; high-fee trades clear instantly. Impatience has a price.
- **Chart UI** — candlesticks, depth chart, and a "sentiment" gauge that literally overreacts to whatever NPCs are saying in the bar.

LDX is where the satire bites: players will absolutely buy the top, panic-sell the bottom, and blame the exchange. Good. That's the point.

---

## 4. Player-Created Memecoins

Any player with enough $DB can mint a memecoin on LDX. The process is deliberately cheap and stupid:

1. **Pick a name and ticker** — profanity filtered, absurdity encouraged.
2. **Seed initial liquidity** — pair your coin against $DB. The ratio is public.
3. **Launch** — the coin appears on LDX with a creator tag and a countdown to the first liquidity unlock.

Rules of the dirt:

- **Creator allocation** — the mint keeps a share for the creator, but it's locked for a protocol-defined period. Dump too early, eat a penalty.
- **Rug mechanics** — creators *can* pull liquidity, and the game will announce it. Rugging is legal, profitable and reputationally eternal.
- **Auto-pricing** — memecoins price purely on pool ratio. No fundamentals, no roadmap, no mercy.
- **Permadeath for dead coins** — if a coin's liquidity falls below a floor for long enough, it's delisted and archived with a tombstone on the exchange.

Players will launch coins about everything. The chipmunk outside the safehouse. The local weather. Their own ex. LDX's job is to let them — and to let other players get wrecked buying in.

---

## 5. Online Gambling in Leonida

If there's one thing Leonida respects, it's a bad bet. Gambling is a core $DB sink and an entertainment loop:

- **Casino floor** — blackjack, roulette, poker, slots, all settled in $DB with disclosable house edge.
- **Sportsbook** — bet on in-game events: races, heist outcomes, even NPC brawls. Odds shift with the room's action.
- **Parimutuel pools** — community betting pools that pay out proportionally; the house takes a cut.
- **Crypto casino** — high-variance, provably-fair-in-universe games. The house edge is bigger, the dopamine is louder.
- **Loss limits** — optional self-set caps, because even Leonida knows a relapse when it sees one.

Winnings are paid in $DB, which means winning at the tables pushes you into the broader market. The casino is a faucet and a sink at the same time, and it never closes.

---

## 6. Wallet, Kiosks & the Parallel Economy

Every player gets a **non-custodial in-game wallet** on first login. It holds $DB, memecoins, and LP positions, and it's the single ledger for the whole crypto economy.

**Test wallet (development environment only):**

GTA6nr9VmsfoKzuni6kJhRaiXCx2e9PoUyrYsemghsci

**Kiosks** are the physical interface: ATM-like terminals scattered across Leonida (convenience stores, gas stations, the back of a strip mall) where players can:

- Convert cash ↔ $DB at a fluctuating spread.
- Buy or sell memecoins.
- Claim faucet drops.
- Print a paper receipt — because nothing says crypto like a thermal-printed IOU.

**The parallel economy** is what happens when enough players use $DB for player-to-player trades: paying for a hit, buying a car off a friend, settling a bet on a race. The wallet becomes the street's ledger — visible to the player, invisible to the taxman. Until it isn't.

---

## 7. Mining, Laundering & Market Crime

$DB's criminal layer is where the economy gets teeth.

**Mining** — players can run a "rig" from an owned property. Rigs consume power (billed in-game) and emit $DB over time. Bigger rigs mean more emissions and a hotter paper trail.

**Laundering** — dirty cash can be washed through the crypto economy at a cost. Laundromats, fronts and shells convert dirty cash into clean $DB, minus a fee and a chance of getting caught. The deeper your operation, the better the rate.

**Market crime:**

- **Wash trading** — trade between your own accounts to fake volume. Cheap, effective, and potentially detectable.
- **Pump & dump** — coordinate a memecoin pump across a crew, then exit. The chart never lies, but the group chat might.
- **Front-running** — read pending swaps and jump the queue. Punishable, if anyone can prove it.
- **Rug pulls** — the classic. Legal, loud, and permanent on the exchange's public ledger.

Every one of these is a game action with a game consequence. The point isn't to prevent crime — it's to make it *fun* and to make the market feel like a place where crime has a price.

---

## 8. Price Simulation Model

$DB price is simulated, not baked in. Each **market tick** (a fixed server interval) recomputes price from supply, demand and momentum.

Inputs:

- **Net flow** — minted minus burned, per tick window.
- **Trade pressure** — buy vs. sell volume on LDX, weighted by size.
- **Sentiment** — a smoothed function of recent NPC and player chatter events.
- **Volatility knob** — a design constant that sets how violently price can move per tick.

Behavioral rules:

- **Momentum carries** — big moves tend to attract more of the same until a threshold flips.
- **Liquidity thins** — as pool depth drops, the same trade moves price further.
- **Mean reversion is a trap** — price trends for long stretches before snapping back.
- **Black swans fire on events** — heists, stadium events and marketing stunts can trigger scripted spikes and crashes.

The model is deliberately legible: a player who understands flow and liquidity can *predict-ish* the chart, while a player who doesn't gets the ride of their life. That gap is the fun.

---

## 9. Architecture & Anti-Cheat

- **Server-authoritative** — all balances, ticks and swaps settle server-side. The client is a display.
- **Deterministic ticks** — the price function is seeded per world instance so replays and audits match exactly.
- **Account binding** — wallets are bound to the player profile; alt-account wash trading is possible but rate-limited and logged.
- **Suspicion scoring** — wash trades, front-running and abnormal liquidity pulls raise a flag, not a ban. Flags feed the economy UI (and the IRS-style NPC audits).
- **Rollback-safe** — if a tick node fails, the economy rolls to the last confirmed ledger state. Nobody keeps a phantom whale trade.

---

## 10. Roadmap

- **Phase 0 — Simulation** — seed wallet, faucet caps, tick determinism, LDX order book.
- **Phase 1 — Launch on GTA Online** — $DB wallet, kiosks, faucet jobs, core swap pairs, casino floor.
- **Phase 2 — Creation layer** — player memecoins, LP positions, rug mechanics, tombstone archive.
- **Phase 3 — Criminal layer** — mining rigs, laundering fronts, market-crime flagging, NPC audits.
- **Phase 4 — Events** — city-wide airdrops, black-swan market events, seasonal economic storylines.

---

## 11. License

Internal design doc for Rockstar Games. Simulation-only. $DB is not a real financial instrument, the test wallet holds no real value, and nobody on the design team is responsible for your degenerate memecoin exit. In-universe.
