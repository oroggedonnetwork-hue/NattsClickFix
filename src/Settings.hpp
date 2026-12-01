#pragma once

#include <array>
#include <functional>
#include <string>
#include <string_view>

namespace pib {
    // Buffer modes, in the order the cycle key steps through them.
    inline constexpr std::array<std::string_view, 2> kModeNames = {
        "Disabled", "12 Frames"
    };
    // GD physics runs at 240 ticks/sec. At 60 FPS, one rendered frame is
    // four physics ticks, so 12 frames = 48 physics ticks.
    inline constexpr std::array<int, 2> kModeTicks = { 0, 48 };

    struct Settings {
        int maxDelay = 2;
        bool bufferReleases = true;
        int jumpHorizon = 120;
        int holdHorizon = 12;
        bool selfCheck = false;
        bool ignoreTwoPlayer = false;
    };

    // Current values, refreshed whenever a setting changes.
    Settings const& settings();

    int modeIndexForName(std::string_view name);
    std::string_view currentModeName();

    // Toggles between Disabled and the full 12-frame correction window.
    void cycleMode();

    // Loads the settings and keeps them current; `onChanged` runs after every
    // reload.
    void initSettings(std::function<void()> onChanged);
}
