#pragma once

namespace slots {

class FeatureState {
public:
    int freeSpinsRemaining() const {
        return freeSpins_;
    }

    bool hasFreeSpins() const {
        return freeSpins_ > 0;
    }

    void awardFreeSpins(int count) {
        if (count > 0) {
            freeSpins_ += count;
        }
    }

    bool consumeFreeSpin() {
        if (freeSpins_ <= 0) {
            return false;
        }
        --freeSpins_;
        return true;
    }

private:
    int freeSpins_ = 0;
};

}
