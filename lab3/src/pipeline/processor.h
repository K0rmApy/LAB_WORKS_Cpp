#pragma once

#include <string>
#include <vector>

// Читает конфигурацию, строит цепочку конвертеров и записывает результат.
void process(const std::string& configPath, const std::string& outputPath,
             const std::vector<std::string>& inputPaths);
