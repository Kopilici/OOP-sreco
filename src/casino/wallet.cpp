#include "wallet.h"

Wallet::Wallet()
    : balance_(1000) {}

int Wallet::balance() const {
    return balance_;
}

bool Wallet::canAfford(int amount) const {
    return amount >= 0 && amount <= balance_;
}

void Wallet::withdraw(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Withdrawal amount must be positive");
    }
    if (!canAfford(amount)) {
        throw std::runtime_error("Insufficient balance");
    }
    balance_ -= amount;
}

void Wallet::deposit(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Deposit amount must be positive");
    }
    balance_ += amount;
}
