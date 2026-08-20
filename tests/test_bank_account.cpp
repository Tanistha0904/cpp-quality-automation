#include "bank_account.h"

#include <gtest/gtest.h>

using qa::BankAccount;

// ---------- Construction ----------

TEST(BankAccountConstruction, DefaultOpeningBalanceIsZero) {
    BankAccount acc("Alice");
    EXPECT_DOUBLE_EQ(acc.balance(), 0.0);
    EXPECT_EQ(acc.owner(), "Alice");
    EXPECT_FALSE(acc.isClosed());
}

TEST(BankAccountConstruction, AcceptsPositiveOpeningBalance) {
    BankAccount acc("Bob", 100.0);
    EXPECT_DOUBLE_EQ(acc.balance(), 100.0);
}

TEST(BankAccountConstruction, RejectsNegativeOpeningBalance) {
    EXPECT_THROW(BankAccount("Carol", -50.0), std::invalid_argument);
}

// ---------- Deposit: positive cases ----------

TEST(BankAccountDeposit, IncreasesBalanceByAmount) {
    BankAccount acc("Alice", 50.0);
    acc.deposit(25.0);
    EXPECT_DOUBLE_EQ(acc.balance(), 75.0);
}

TEST(BankAccountDeposit, MultipleDepositsAccumulate) {
    BankAccount acc("Alice");
    acc.deposit(10.0);
    acc.deposit(20.0);
    acc.deposit(30.0);
    EXPECT_DOUBLE_EQ(acc.balance(), 60.0);
}

// ---------- Deposit: negative / edge cases ----------

TEST(BankAccountDeposit, RejectsZeroAmount) {
    BankAccount acc("Alice");
    EXPECT_THROW(acc.deposit(0.0), std::invalid_argument);
}

TEST(BankAccountDeposit, RejectsNegativeAmount) {
    BankAccount acc("Alice");
    EXPECT_THROW(acc.deposit(-10.0), std::invalid_argument);
}

TEST(BankAccountDeposit, ThrowsWhenAccountClosed) {
    BankAccount acc("Alice", 10.0);
    acc.close();
    EXPECT_THROW(acc.deposit(5.0), std::runtime_error);
}

// ---------- Withdraw: positive cases ----------

TEST(BankAccountWithdraw, DecreasesBalanceByAmount) {
    BankAccount acc("Alice", 100.0);
    acc.withdraw(40.0);
    EXPECT_DOUBLE_EQ(acc.balance(), 60.0);
}

TEST(BankAccountWithdraw, AllowsWithdrawingExactBalanceToZero) {
    BankAccount acc("Alice", 100.0);
    acc.withdraw(100.0);
    EXPECT_DOUBLE_EQ(acc.balance(), 0.0);
}

// ---------- Withdraw: negative / edge cases ----------

TEST(BankAccountWithdraw, RejectsZeroAmount) {
    BankAccount acc("Alice", 100.0);
    EXPECT_THROW(acc.withdraw(0.0), std::invalid_argument);
}

TEST(BankAccountWithdraw, RejectsNegativeAmount) {
    BankAccount acc("Alice", 100.0);
    EXPECT_THROW(acc.withdraw(-5.0), std::invalid_argument);
}

TEST(BankAccountWithdraw, ThrowsOnInsufficientFunds) {
    BankAccount acc("Alice", 30.0);
    EXPECT_THROW(acc.withdraw(30.01), std::runtime_error);
}

TEST(BankAccountWithdraw, ThrowsWhenAccountClosed) {
    BankAccount acc("Alice", 50.0);
    acc.close();
    EXPECT_THROW(acc.withdraw(10.0), std::runtime_error);
}

// ---------- Close ----------

TEST(BankAccountClose, MarksAccountAsClosed) {
    BankAccount acc("Alice", 10.0);
    acc.close();
    EXPECT_TRUE(acc.isClosed());
}

TEST(BankAccountClose, ClosingAlreadyClosedAccountThrows) {
    BankAccount acc("Alice");
    acc.close();
    EXPECT_THROW(acc.close(), std::runtime_error);
}

// ---------- Combined workflow (integration-style unit test) ----------

TEST(BankAccountWorkflow, DepositThenPartialWithdrawLeavesCorrectBalance) {
    BankAccount acc("Alice", 0.0);
    acc.deposit(200.0);
    acc.withdraw(75.5);
    acc.deposit(10.5);
    EXPECT_DOUBLE_EQ(acc.balance(), 135.0);
}
