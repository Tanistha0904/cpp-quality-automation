#pragma once

#include <stdexcept>
#include <string>

namespace qa {

// A minimal bank account model used as the subject under test for the
// unit test automation suite. Business rules are intentionally strict
// so they generate meaningful edge cases:
//
//   - Balance can never go negative (no overdraft).
//   - Deposits and withdrawals of zero or negative amounts are invalid.
//   - A closed account rejects all further deposits/withdrawals.
//   - Withdrawing more than the balance throws std::runtime_error.
class BankAccount {
public:
    explicit BankAccount(std::string owner, double openingBalance = 0.0);

    void deposit(double amount);
    void withdraw(double amount);
    void close();

    double balance() const;
    const std::string& owner() const;
    bool isClosed() const;

private:
    std::string owner_;
    double balance_;
    bool closed_;

    void ensureOpen() const;
};

}  // namespace qa
