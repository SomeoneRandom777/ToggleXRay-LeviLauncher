#include "mod/Config.h"
namespace toggle_xray {
nlohmann::json makeDefaultConfigJson() { return pl::config::defaultJson(ModConfig{}); }
nlohmann::json makeConfigSchemaJson() { return pl::config::schema(ModConfig{}); }
}
