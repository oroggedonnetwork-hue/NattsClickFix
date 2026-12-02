#include "Settings.hpp"

#include <Geode/loader/Mod.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <algorithm>

using namespace geode::prelude;

namespace pib {
    namespace {
        Settings g_settings;
        bool g_enabled = true;

        void reload() {
            auto mod = Mod::get();
            int frames = static_cast<int>(
                mod->getSettingValue<int64_t>("max-frames")
            );

            frames = std::clamp(frames, 1, 60);
            g_settings.maxDelay = frames * 4;
            g_settings.enabled = g_enabled;
            g_settings.bufferReleases = mod->getSettingValue<bool>("buffer-releases");
            g_settings.jumpHorizon = static_cast<int>(mod->getSettingValue<int64_t>("jump-horizon"));
            g_settings.holdHorizon = static_cast<int>(mod->getSettingValue<int64_t>("hold-horizon"));
            g_settings.selfCheck = mod->getSettingValue<bool>("self-check");
            g_settings.ignoreTwoPlayer = mod->getSettingValue<bool>("ignore-two-player");
        }
    }

    Settings const& settings() {
        return g_settings;
    }

    void cycleMode() {
        g_enabled = !g_enabled;
        reload();
    }

    void initSettings(std::function<void()> onChanged) {
        reload();
        listenForAllSettingChanges([onChanged = std::move(onChanged)](std::string_view, std::shared_ptr<SettingV3>) {
            reload();
            if (onChanged) onChanged();
        });
    }
}
