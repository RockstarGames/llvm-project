#include "ledger_sim.hpp"

#include <iostream>

int main() {
    using baitcoin::Ledger;
    try {
        Ledger ledger;
        ledger.open_account("treasury", 1'000);
        ledger.open_account("player-a", 100);
        ledger.open_account("player-b", 0);

        ledger.transfer("reward-0001", "treasury", "player-a", 250);
        ledger.transfer("purchase-0001", "player-a", "player-b", 75);
        const Ledger replayed = Ledger::replay(ledger.history());

        std::cout << "BaitCoin deterministic ledger simulation\n";
        std::cout << "Treasury: " << ledger.balance_of("treasury") << '\n';
        std::cout << "Player A: " << ledger.balance_of("player-a") << '\n';
        std::cout << "Player B: " << ledger.balance_of("player-b") << '\n';
        std::cout << "Operations: " << ledger.transaction_count() << '\n';
        std::cout << "Replay matches: " << std::boolalpha
                  << (ledger.balance_of("treasury") == replayed.balance_of("treasury")
                      && ledger.balance_of("player-a") == replayed.balance_of("player-a")
                      && ledger.balance_of("player-b") == replayed.balance_of("player-b")) << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Simulation error: " << error.what() << '\n';
        return 1;
    }
}
