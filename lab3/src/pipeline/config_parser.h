#pragma once

#include <fstream>
#include <string>
#include <vector>

// Одна строка конфигурации: имя конвертера и его аргументы.
struct ConfigEntry {
    std::string name;
    std::vector<std::string> args;
    std::size_t line;
};

class ConfigParser {
public:
    explicit ConfigParser(const std::string& path);

    std::vector<ConfigEntry> parse();

private:
    std::string path_;
    std::ifstream file_;
};
