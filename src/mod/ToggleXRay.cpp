#include "mod/ToggleXRay.h"

#include <pl/ModMenu.hpp>

#include <filesystem>
#include <string>

namespace toggle_xray {
namespace {
constexpr std::string_view kModuleId = "toggle_xray.ore_visibility";

std::string asMenuBool(bool value) { return value ? "true" : "false"; }

bool parseMenuBool(std::string_view value, bool fallback) {
    if (value == "true" || value == "1" || value == "on" || value == "enabled") return true;
    if (value == "false" || value == "0" || value == "off" || value == "disabled") return false;
    return fallback;
}

bool isOurModule(std::string_view moduleId) { return moduleId == kModuleId; }
} // namespace

ToggleXRayMod& ToggleXRayMod::instance() {
    static ToggleXRayMod mod;
    return mod;
}

ToggleXRayMod::ToggleXRayMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool ToggleXRayMod::load() {
    auto& self = getSelf();
    std::error_code ec;
    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error("Could not create config directory: {}", ec.message());
        return false;
    }

    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().error("Could not load ToggleXRay config");
        mConfigFile.reset();
        return false;
    }

    mConfig = mConfigFile->value();
    self.getLogger().info("ToggleXRay config loaded");
    return true;
}

bool ToggleXRayMod::enable() {
    const bool registered = pl::modmenu::ModuleBuilder(
        std::string(kModuleId), "Toggle X-Ray")
        .modId(getSelf().getId())
        .description("Toggle the ore-visibility module and choose which ores it targets.")
        .defaultEnabled(mConfig.enabled)
        .onToggle(onModuleToggle)
        .config("diamond", "Diamond Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.diamond))
        .config("emerald", "Emerald Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.emerald))
        .config("gold", "Gold Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.gold))
        .config("iron", "Iron Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.iron))
        .config("copper", "Copper Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.copper))
        .config("redstone", "Redstone Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.redstone))
        .config("lapis", "Lapis Lazuli Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.lapis))
        .config("coal", "Coal Ore", pl::modmenu::ConfigType::Toggle, asMenuBool(mConfig.coal))
        .onConfigChanged(onConfigChanged)
        .registerModule();

    if (!registered) {
        getSelf().getLogger().error("Could not register Toggle X-Ray in the Mod Menu");
        return false;
    }

    getSelf().getLogger().info("Toggle X-Ray menu module registered");
    getSelf().getLogger().warn("Ore rendering hook is not installed yet; the menu/configuration works, but blocks are not transparent yet");
    return true;
}

bool ToggleXRayMod::disable() {
    pl::modmenu::unregisterModule(kModuleId);
    getSelf().getLogger().info("Toggle X-Ray module unregistered");
    return true;
}

bool ToggleXRayMod::unload() {
    pl::modmenu::unregisterModule(kModuleId);
    std::lock_guard lock(mConfigMutex);
    mConfigFile.reset();
    getSelf().getLogger().info("Toggle X-Ray unloaded");
    return true;
}

void ToggleXRayMod::onModuleToggle(std::string_view moduleId, bool enabled) {
    instance().handleModuleToggle(moduleId, enabled);
}

void ToggleXRayMod::onConfigChanged(std::string_view moduleId, std::string_view key, std::string_view value) {
    instance().handleConfigChanged(moduleId, key, value);
}

void ToggleXRayMod::handleModuleToggle(std::string_view moduleId, bool enabled) {
    if (!isOurModule(moduleId)) return;
    std::lock_guard lock(mConfigMutex);
    if (!mConfigFile) return;
    mConfigFile->value().enabled = enabled;
    mConfig.enabled = enabled;
    saveConfigLocked("module toggle");
    getSelf().getLogger().info("X-Ray requested: {}", enabled ? "ON" : "OFF");
}

void ToggleXRayMod::handleConfigChanged(std::string_view moduleId, std::string_view key, std::string_view value) {
    if (!isOurModule(moduleId)) return;
    std::lock_guard lock(mConfigMutex);
    if (!mConfigFile) return;

    auto& config = mConfigFile->value();
    if (key == "diamond") config.diamond = parseMenuBool(value, config.diamond);
    else if (key == "emerald") config.emerald = parseMenuBool(value, config.emerald);
    else if (key == "gold") config.gold = parseMenuBool(value, config.gold);
    else if (key == "iron") config.iron = parseMenuBool(value, config.iron);
    else if (key == "copper") config.copper = parseMenuBool(value, config.copper);
    else if (key == "redstone") config.redstone = parseMenuBool(value, config.redstone);
    else if (key == "lapis") config.lapis = parseMenuBool(value, config.lapis);
    else if (key == "coal") config.coal = parseMenuBool(value, config.coal);
    else return;

    mConfig = config;
    saveConfigLocked(key);
}

bool ToggleXRayMod::saveConfigLocked(std::string_view reason) {
    if (!mConfigFile) return false;
    if (!mConfigFile->save()) {
        getSelf().getLogger().warn("Could not save config after {}", reason);
        return false;
    }
    getSelf().getLogger().debug("Saved config after {}", reason);
    return true;
}
} // namespace toggle_xray
