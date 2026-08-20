#include "bank_account.h"

namespace qa {

BankAccount::BankAccount(std::string owner, double openingBalance)
    : owner_(std::move(owner)), balance_(0.0), closed_(false) {
    if (openingBalance < 0.0) {
        throw std::invalid_argument("Opening balance cannot be negative");
    }
    balance_ = openingBalance;
}

void BankAccount::ensureOpen() const {
    if (closed_) {
        throw std::runtime_error("Account is closed");
    }
}

void BankAccount::deposit(double amount) {
    ensureOpen();
    if (amount <= 0.0) {
        throw std::invalid_argument("Deposit amount must be positive");
    }
    balance_ += amount;
}

void BankAccount::withdraw(double amount) {
    ensureOpen();
    if (amount <= 0.0) {
        throw std::invalid_argument("Withdrawal amount must be positive");
    }
    if (amount > balance_) {
        throw std::runtime_error("Insufficient funds");
    }
    balance_ -= amount;
}

void BankAccount::close() {
    ensureOpen();
    closed_ = true;
}

double BankAccount::balance() const {
    return balance_;
}

const std::string& BankAccount::owner() const {
    return owner_;
}

bool BankAccount::isClosed() const {
    return closed_;
}

}  // namespace qa
