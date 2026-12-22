#pragma once

#include "slot_types.h"
#include <vector>

namespace slots {

struct SlotConfig {
    int rows = 3;
    std::vector<std::vector<ReelSymbol>> reels;
    std::vector<Payline> paylines;
    std::vector<PayoutRule> payouts;
    ScatterRule scatter;
};

}
