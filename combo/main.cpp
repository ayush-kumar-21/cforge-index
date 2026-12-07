// One program using many index libraries at once. Catches what one-library
// smoke tests cannot: duplicate symbols (two copies of fmt), conflicting
// defines or include paths between libraries.
#include <CLI/CLI.hpp>
#include <cJSON.h>
#include <fmt/format.h>
#include <lz4.h>
#include <nlohmann/json.hpp>
#include <pugixml.hpp>
#include <spdlog/spdlog.h>
#include <tinyxml2.h>
#include <zlib.h>

int main(int argc, char** argv) {
    CLI::App app{"combo"};
    CLI11_PARSE(app, argc, argv);
    spdlog::set_level(spdlog::level::off);
    spdlog::info("{}", fmt::format("{}", nlohmann::json{{"k", 1}}.dump()));
    pugi::xml_document px;
    tinyxml2::XMLDocument tx;
    cJSON* c = cJSON_CreateObject();
    cJSON_Delete(c);
    return zlibVersion()[0] == 0 || LZ4_versionNumber() == 0;
}
