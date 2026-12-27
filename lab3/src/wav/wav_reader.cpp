#include "wav/wav_reader.h"
#include <algorithm>
#include <vector>

#include "common/errors.h"

WavReader::WavReader(const std::string& path) : path_(path), file_(path, std::ios::binary) {
    if (!file_) {
        throw FileError("cannot open input file: " + path);
    }
    parseHeader();
}

void WavReader::readBytes(char* data, std::size_t size) {
    if (!file_.read(data, static_cast<std::streamsize>(size))) {
        throw WavFormatError(path_ + ": unexpected end of file");
    }
}

std::uint16_t WavReader::readU16() {
    unsigned char b[2];
    readBytes(reinterpret_cast<char*>(b), sizeof(b));
    return static_cast<std::uint16_t>(b[0] | (b[1] << 8));
}

std::uint32_t WavReader::readU32() {
    const std::uint32_t low = readU16();
    const std::uint32_t high = readU16();
    return low | (high << 16);
}

void WavReader::parseHeader() {
    char riff[4];
    char wave[4];
    readBytes(riff, 4);
    readU32();
    readBytes(wave, 4);
    if (std::string(riff, 4) != "RIFF" || std::string(wave, 4) != "WAVE") {
        throw WavFormatError(path_ + ": not a WAV file");
    }

    bool hasFormat = false;
    while (true) {
        char id[4];
        readBytes(id, 4);
        const std::uint32_t size = readU32();
        const std::string chunk(id, 4);
        const std::streamoff start = file_.tellg();

        if (chunk == "fmt ") {
            if (size < 16) {
                throw WavFormatError(path_ + ": fmt chunk is too small");
            }
            const std::uint16_t audioFormat = readU16();
            const std::uint16_t channels = readU16();
            const std::uint32_t sampleRate = readU32();
            readU32();  // byte rate
            readU16();  // block align
            const std::uint16_t bits = readU16();

            if (audioFormat != 1) {
                throw UnsupportedFormatError(path_ + ": only PCM is supported");
            }
            if (channels != 1) {
                throw UnsupportedFormatError(path_ + ": only mono is supported");
            }
            if (bits != 16) {
                throw UnsupportedFormatError(path_ + ": only 16 bit samples are supported");
            }
            if (sampleRate != SAMPLE_RATE) {
                throw UnsupportedFormatError(path_ + ": only 44100 Hz is supported");
            }
            hasFormat = true;
        } else if (chunk == "data") {
            if (!hasFormat) {
                throw WavFormatError(path_ + ": no fmt chunk before data");
            }
            file_.seekg(0, std::ios::end);
            const std::streamoff available = file_.tellg() - start;
            if (static_cast<std::streamoff>(size) > available || size % 2 != 0) {
                throw WavFormatError(path_ + ": data chunk is damaged");
            }
            file_.seekg(start);
            samplesLeft_ = size / 2;
            return;
        }

        // Чанки выравниваются по чётной границе.
        file_.seekg(start + static_cast<std::streamoff>(size) + (size % 2));
    }
}

std::size_t WavReader::read(std::int16_t* buffer, std::size_t count) {
    const auto toRead = static_cast<std::size_t>(std::min<std::uint64_t>(count, samplesLeft_));
    if (toRead == 0) {
        return 0;
    }

    std::vector<unsigned char> bytes(toRead * 2);
    readBytes(reinterpret_cast<char*>(bytes.data()), bytes.size());
    for (std::size_t i = 0; i < toRead; ++i) {
        buffer[i] = static_cast<std::int16_t>(bytes[2 * i] | (bytes[2 * i + 1] << 8));
    }

    samplesLeft_ -= toRead;
    return toRead;
}
