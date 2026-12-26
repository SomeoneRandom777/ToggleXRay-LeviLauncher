#pragma once

#include <string_view>
#include <pl/Config.hpp>

namespace toggle_xray {
struct ModConfig {
    int version = 1;
    bool enabled = false;
    bool diamond = true;
    bool emerald = true;
    bool gold = true;
    bool iron = true;
    bool copper = false;
    bool redstone = false;
    bool lapis = false;
    bool coal = false;
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();
}

template <> struct pl::config::Schema<toggle_xray::ModConfig> {
    static constexpr std::string_view title = "Toggle X-Ray";
    static constexpr std::string_view description = "X-Ray module settings. Ore filters are persisted for the renderer module.";
    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version") return {.title = "Version", .readOnly = true};
        if (name == "enabled") return {.title = "Enabled", .description = "Master switch for X-Ray."};
        if (name == "diamond") return {.title = "Diamond ore"};
        if (name == "emerald") return {.title = "Emerald ore"};
        if (name == "gold") return {.title = "Gold ore"};
        if (name == "iron") return {.title = "Iron ore"};
        if (name == "copper") return {.title = "Copper ore"};
        if (name == "redstone") return {.title = "Redstone ore"};
        if (name == "lapis") return {.title = "Lapis ore"};
        if (name == "coal") return {.title = "Coal ore"};
        return {};
    }
};
