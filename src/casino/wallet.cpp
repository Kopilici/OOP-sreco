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
        throw std::invalid_argument("Mora biti pozitivan iznos");
    }
    if (!canAfford(amount)) {
        throw std::runtime_error("Nedovoljan iznos");
    }
    balance_ -= amount;
}

void Wallet::deposit(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Depozit mora biti pozitivan");
    }
    balance_ += amount;
}
