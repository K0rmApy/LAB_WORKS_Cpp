#pragma once

#include <fstream>
#include <string>

#include "common/sample_stream.h"

// Читает WAV-файл (PCM, моно, 16 бит, 44100 Гц) по частям.
class WavReader : public SampleStream {
public:
    explicit WavReader(const std::string& path);

    std::size_t read(std::int16_t* buffer, std::size_t count) override;

private:
    void parseHeader();
    void readBytes(char* data, std::size_t size);
    std::uint16_t readU16();
    std::uint32_t readU32();

    std::string path_;
    std::ifstream file_;
    std::uint64_t samplesLeft_ = 0;
};
