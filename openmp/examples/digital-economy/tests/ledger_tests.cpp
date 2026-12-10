#include "../src/ledger_sim.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {
int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

template <typename Callable>
void expect_throw(Callable&& callable, const std::string& message) {
    try { callable(); expect(false, message); }
    catch (const std::exception&) { /* expected */ }
}
}

int main() {
    using baitcoin::Ledger;
    using baitcoin::OperationType;

    Ledger ledger;
    ledger.open_account("treasury", 1'000);
    ledger.open_account("alice", 100);
    ledger.open_account("bob", 0);
    ledger.transfer("reward-1", "treasury", "alice", 250);
    ledger.transfer("purchase-1", "alice", "bob", 75);

    expect(ledger.balance_of("treasury") == 750, "Treasury debit");
    expect(ledger.balance_of("alice") == 275, "Alice balance");
    expect(ledger.balance_of("bob") == 75, "Bob balance");
    expect(ledger.transaction_count() == 5, "Operation history length");
    expect(ledger.history()[3].type == OperationType::transfer, "Operation type retained");
    expect(ledger.history()[3].transaction_id == "reward-1", "Transaction id retained");

    expect_throw([&] { ledger.transfer("reward-1", "treasury", "alice", 1); }, "Duplicate id rejected");
    expect(ledger.balance_of("treasury") == 750, "Duplicate attempt has no side effects");
    expect_throw([&] { ledger.transfer("overspend", "bob", "alice", 76); }, "Insufficient funds rejected");
    expect(ledger.balance_of("bob") == 75, "Failed transfer preserves balance");
    expect_throw([&] { ledger.transfer("zero", "treasury", "alice", 0); }, "Zero transfer rejected");
    expect_throw([&] { ledger.transfer("missing", "nobody", "alice", 1); }, "Unknown source rejected");
    expect_throw([&] { ledger.open_account("alice"); }, "Duplicate account rejected");

    Ledger overflow;
    overflow.open_account("source", 10);
    overflow.open_account("destination", UINT64_MAX);
    expect_throw([&] { overflow.transfer("overflow", "source", "destination", 1); }, "Overflow rejected");

    const Ledger replayed = Ledger::replay(ledger.history());
    expect(replayed.balance_of("treasury") == 750, "Replay treasury");
    expect(replayed.balance_of("alice") == 275, "Replay Alice");
    expect(replayed.balance_of("bob") == 75, "Replay Bob");
    expect(replayed.transaction_count() == ledger.transaction_count(), "Replay operation count");
    expect(replayed.history()[4].transaction_id == "purchase-1", "Replay order preserved");

    if (failures == 0) {
        std::cout << "PASS: 19 ledger checks\n";
        return 0;
    }
    std::cerr << failures << " checks failed\n";
    return 1;
}
