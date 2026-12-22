#pragma once

#include <stdexcept>

class Wallet {
public:
    Wallet();

    int balance() const;
    bool canAfford(int amount) const;
    void withdraw(int amount);
    void deposit(int amount);

private:
    int balance_;
};
