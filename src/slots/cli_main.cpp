#include "core/slot_machine.h"
#include "games/demo_game.h"
#include <iostream>

int main() {
    slots::SlotMachine machine(slots::makeDemoGame());
    constexpr int bet = 10;

    for (int round = 1; round <= 20; ++round) {
        const auto result = machine.spin(bet);
        std::cout << "Vrtnja " << round << ":\n";
        for (int row = 0; row < 3; ++row) {
            for (const auto& reel : result.reels) {
                std::cout << reel[row].label << ' ';
            }
            std::cout << '\n';
        }
        std::cout << "Linije: " << result.linePayout
                  << " | Scatter: " << result.scatterPayout
                  << " | Ukupno: " << result.totalPayout
                  << " | Besplatne vrtnje: " << result.freeSpinsRemaining << "\n\n";
    }
}
