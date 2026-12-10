#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace baitcoin {

using Amount = std::uint64_t;

enum class OperationType { open_account, transfer };

struct Operation {
    OperationType type;
    std::string transaction_id;
    std::string from;
    std::string to;
    Amount amount;
};

class Ledger {
public:
    void open_account(const std::string& account, Amount initial_balance = 0) {
        if (account.empty()) throw std::invalid_argument("Account id cannot be empty");
        if (accounts_.count(account) != 0) throw std::invalid_argument("Account already exists");
        accounts_.emplace(account, initial_balance);
        history_.push_back({OperationType::open_account, account, account, account, initial_balance});
    }

    void transfer(const std::string& transaction_id, const std::string& from,
                  const std::string& to, Amount amount) {
        if (transaction_id.empty()) throw std::invalid_argument("Transaction id cannot be empty");
        if (transaction_ids_.count(transaction_id) != 0) {
            throw std::invalid_argument("Duplicate transaction id: " + transaction_id);
        }
        if (amount == 0) throw std::invalid_argument("Amount must be greater than zero");
        if (accounts_.count(from) == 0 || accounts_.count(to) == 0) {
            throw std::invalid_argument("Both accounts must exist");
        }
        if (from == to) throw std::invalid_argument("Source and destination must differ");
        if (accounts_[from] < amount) throw std::runtime_error("Insufficient funds");
        if (accounts_[to] > UINT64_MAX - amount) throw std::runtime_error("Balance overflow");

        transaction_ids_.insert(transaction_id);
        accounts_[from] -= amount;
        accounts_[to] += amount;
        history_.push_back({OperationType::transfer, transaction_id, from, to, amount});
    }

    [[nodiscard]] Amount balance_of(const std::string& account) const {
        const auto it = accounts_.find(account);
        if (it == accounts_.end()) throw std::invalid_argument("Unknown account");
        return it->second;
    }

    [[nodiscard]] std::size_t transaction_count() const { return history_.size(); }
    [[nodiscard]] const std::vector<Operation>& history() const { return history_; }

    static Ledger replay(const std::vector<Operation>& history) {
        Ledger ledger;
        for (const auto& operation : history) {
            if (operation.type == OperationType::open_account) {
                ledger.open_account(operation.from, operation.amount);
            } else {
                ledger.transfer(operation.transaction_id, operation.from, operation.to, operation.amount);
            }
        }
        return ledger;
    }

private:
    std::unordered_map<std::string, Amount> accounts_;
    std::unordered_set<std::string> transaction_ids_;
    std::vector<Operation> history_;
};

} // namespace baitcoin
