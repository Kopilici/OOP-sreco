#pragma once

#include <string>
#include <vector>

namespace slots {

struct Symbol {
    std::string id;
    std::string label;
};

struct ReelSymbol {
    Symbol symbol;
    int weight;
};

struct Payline {
    std::vector<int> rows;
};

struct PayoutRule {
    std::string symbolId;
    int count;
    int multiplier;
};

struct ScatterRule {
    std::string symbolId;
    int count;
    int multiplier;
    int freeSpins;
};

struct SpinResult {
    std::vector<std::vector<Symbol>> reels;
    int linePayout = 0;
    int scatterPayout = 0;
    int totalPayout = 0;
    int awardedFreeSpins = 0;
    int freeSpinsRemaining = 0;
};

}
