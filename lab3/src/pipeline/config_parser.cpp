#include "pipeline/config_parser.h"

#include <sstream>

#include "common/errors.h"

ConfigParser::ConfigParser(const std::string& path) : path_(path), file_(path) {
    if (!file_) {
        throw FileError("cannot open config file: " + path);
    }
}

std::vector<ConfigEntry> ConfigParser::parse() {
    std::vector<ConfigEntry> entries;
    std::string line;

    for (std::size_t number = 1; std::getline(file_, line); ++number) {
        // Блокнот Windows может добавить BOM в начало файла.
        if (number == 1 && line.rfind("\xEF\xBB\xBF", 0) == 0) {
            line.erase(0, 3);
        }

        std::istringstream words(line);
        ConfigEntry entry;
        entry.line = number;
        if (!(words >> entry.name) || entry.name[0] == '#') {
            continue;
        }
        for (std::string arg; words >> arg;) {
            entry.args.push_back(arg);
        }
        entries.push_back(std::move(entry));
    }

    if (file_.bad()) {
        throw FileError("cannot read config file: " + path_);
    }
    return entries;
}
