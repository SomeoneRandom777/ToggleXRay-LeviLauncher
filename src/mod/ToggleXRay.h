#pragma once
#include <optional>
#include <mutex>
#include <string_view>
#include <pl/Mod.hpp>
#include "mod/Config.h"

namespace toggle_xray {
class ToggleXRayMod {
public:
    static ToggleXRayMod& instance();
    ToggleXRayMod();
    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }
    bool load();
    bool enable();
    bool disable();
    bool unload();
private:
    ll::mod::NativeMod& mSelf;
    ModConfig mConfig;
    std::optional<pl::config::ConfigFile<ModConfig>> mConfigFile;
    std::mutex mConfigMutex;

    static void onModuleToggle(std::string_view moduleId, bool enabled);
    static void onConfigChanged(std::string_view moduleId, std::string_view key, std::string_view value);
    void handleModuleToggle(std::string_view moduleId, bool enabled);
    void handleConfigChanged(std::string_view moduleId, std::string_view key, std::string_view value);
    bool saveConfigLocked(std::string_view reason);
};
}
