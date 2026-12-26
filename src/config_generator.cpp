#include "mod/Config.h"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {
bool writeJson(const std::filesystem::path& path, const nlohmann::json& value) {
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
    if (ec) { std::cerr << "Directory error: " << ec.message() << '\n'; return false; }
    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream) { std::cerr << "Could not open " << path << '\n'; return false; }
    stream << value.dump(2) << '\n';
    return stream.good();
}
}
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: config_generator <output-dir>\n"; return 2; }
    const std::filesystem::path out = argv[1];
    if (!writeJson(out / "config.json", toggle_xray::makeDefaultConfigJson())) return 1;
    if (!writeJson(out / "config.schema.json", toggle_xray::makeConfigSchemaJson())) return 1;
    return 0;
}
