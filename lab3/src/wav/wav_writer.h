#pragma once

#include <string>

#include "common/sample_stream.h"

// Записывает весь поток в WAV-файл с минимальным заголовком.
void writeWav(const std::string& path, SampleStream& stream);
