#pragma once

#include "../core/slot_config.h"

namespace slots {

inline SlotConfig makeDemoGame() {
    const Symbol cherry{"cherry", "CH"};
    const Symbol lemon{"lemon", "LE"};
    const Symbol bell{"bell", "BE"};
    const Symbol seven{"seven", "7"};
    const Symbol scatter{"scatter", "SC"};

    SlotConfig config;
    config.rows = 3;
    config.reels = {
        {{cherry, 5}, {lemon, 5}, {bell, 3}, {seven, 2}, {scatter, 1}},
        {{cherry, 5}, {lemon, 5}, {bell, 3}, {seven, 2}, {scatter, 1}},
        {{cherry, 5}, {lemon, 5}, {bell, 3}, {seven, 2}, {scatter, 1}}
    };
    config.paylines = {{{0, 0, 0}}, {{1, 1, 1}}, {{2, 2, 2}}, {{0, 1, 2}}, {{2, 1, 0}}};
    config.payouts = {{"cherry", 3, 5}, {"lemon", 3, 4}, {"bell", 3, 8}, {"seven", 3, 15}};
    config.scatter = {"scatter", 3, 2, 5};
    return config;
}

}
