#include "slot_machine.h"
#include <algorithm>
#include <stdexcept>

namespace slots {

SlotMachine::SlotMachine(SlotConfig config)
    : config_(std::move(config)), random_(std::random_device{}()) {
    validate();
}

void SlotMachine::validate() const {
    if (config_.rows <= 0 || config_.reels.empty()) {
        throw std::invalid_argument("Slot configuration must contain rows and reels");
    }
    for (const auto& reel : config_.reels) {
        if (reel.empty() || std::any_of(reel.begin(), reel.end(), [](const ReelSymbol& item) { return item.weight <= 0; })) {
            throw std::invalid_argument("Each reel must contain symbols with positive weights");
        }
    }
    for (const auto& line : config_.paylines) {
        if (line.rows.size() != config_.reels.size() || std::any_of(line.rows.begin(), line.rows.end(), [this](int row) { return row < 0 || row >= config_.rows; })) {
            throw std::invalid_argument("Payline does not match the reel layout");
        }
    }
}

SpinResult SlotMachine::spin(int bet) {
    if (bet <= 0) {
        throw std::invalid_argument("Bet must be positive");
    }

    const bool freeSpin = featureState_.consumeFreeSpin();
    SpinResult result;
    result.reels.resize(config_.reels.size());

    for (std::size_t reelIndex = 0; reelIndex < config_.reels.size(); ++reelIndex) {
        const auto& reel = config_.reels[reelIndex];
        int totalWeight = 0;
        for (const auto& item : reel) totalWeight += item.weight;
        std::uniform_int_distribution<int> pick(1, totalWeight);

        for (int row = 0; row < config_.rows; ++row) {
            int value = pick(random_);
            for (const auto& item : reel) {
                value -= item.weight;
                if (value <= 0) {
                    result.reels[reelIndex].push_back(item.symbol);
                    break;
                }
            }
        }
    }

    for (const auto& line : config_.paylines) {
        const std::string& symbolId = result.reels[0][line.rows[0]].id;
        bool matched = true;
        for (std::size_t reelIndex = 0; reelIndex < line.rows.size(); ++reelIndex) {
            if (result.reels[reelIndex][line.rows[reelIndex]].id != symbolId) {
                matched = false;
                break;
            }
        }
        if (!matched) continue;

        for (const auto& payout : config_.payouts) {
            if (payout.symbolId == symbolId && payout.count == static_cast<int>(config_.reels.size())) {
                result.linePayout += bet * payout.multiplier;
                break;
            }
        }
    }

    int scatterCount = 0;
    for (const auto& reel : result.reels) {
        for (const auto& symbol : reel) {
            if (symbol.id == config_.scatter.symbolId) ++scatterCount;
        }
    }
    if (scatterCount >= config_.scatter.count) {
        result.scatterPayout = bet * config_.scatter.multiplier;
        result.awardedFreeSpins = config_.scatter.freeSpins;
        featureState_.awardFreeSpins(result.awardedFreeSpins);
    }

    result.totalPayout = result.linePayout + result.scatterPayout;
    result.freeSpinsRemaining = featureState_.freeSpinsRemaining();
    (void)freeSpin;
    return result;
}

const FeatureState& SlotMachine::featureState() const {
    return featureState_;
}

}
