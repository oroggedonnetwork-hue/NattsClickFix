#pragma once

#include <functional>

namespace pib {
    struct Settings {
        int maxDelay = 48;
        bool enabled = true;
        bool bufferReleases = true;
        int jumpHorizon = 120;
        int holdHorizon = 12;
        bool selfCheck = false;
        bool ignoreTwoPlayer = false;
    };

    Settings const& settings();

    void cycleMode();

    void initSettings(std::function<void()> onChanged);
}
