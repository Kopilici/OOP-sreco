#pragma once
#include <string>
#include "button.h"
#include "../casino/wallet.h"
#include "../slots/core/slot_machine.h"

// AI-AST: Claude
// Zaslon slotova: cita mis i tipke, poziva logiku (SlotMachine) i crta rezultat.
class SlotsScreen{

private:

    static constexpr int minBet = 10;
    static constexpr int betStep = 10;

    void spin();

    Wallet& wallet_;
    slots::SlotMachine machine_;   // clan klase, jer pamti besplatne vrtnje
    slots::SpinResult result_;     // rezultat zadnje vrtnje (prazan prije prve)
    int bet_ = minBet;
    std::string message_ = "Odaberi ulog i zavrti";

    Button minusButton_{{250,420,60,50},"-"};
    Button plusButton_{{490,420,60,50},"+"};
    Button spinButton_{{300,490,200,60},"Zavrti"};

    public:

    
    SlotsScreen(Wallet& wallet);

    void update();
    void draw() const;


};
