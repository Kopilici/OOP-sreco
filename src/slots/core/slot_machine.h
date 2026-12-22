#pragma once

#include "slot_config.h"
#include "../../slots/features/feature_state.h"
#include <random>

namespace slots {

class SlotMachine {
public:
    explicit SlotMachine(SlotConfig config);
    SpinResult spin(int bet);
    const FeatureState& featureState() const;

private:
    SlotConfig config_;
    FeatureState featureState_;
    std::mt19937 random_;

    void validate() const;
};

}
