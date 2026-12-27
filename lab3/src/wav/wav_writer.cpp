#include "wav/wav_writer.h"

#include <fstream>
#include <vector>

#include "common/errors.h"

namespace {

void putU16(std::ostream& out, std::uint16_t value) {
    out.put(static_cast<char>(value & 0xFF));
    out.put(static_cast<char>(value >> 8));
}

void putU32(std::ostream& out, std::uint32_t value) {
    putU16(out, static_cast<std::uint16_t>(value & 0xFFFF));
    putU16(out, static_cast<std::uint16_t>(value >> 16));
}

void putHeader(std::ostream& out, std::uint32_t dataSize) {
    out.write("RIFF", 4);
    putU32(out, 36 + dataSize);
    out.write("WAVE", 4);
    out.write("fmt ", 4);
    putU32(out, 16);
    putU16(out, 1);  // PCM
    putU16(out, 1);  // моно
    putU32(out, SAMPLE_RATE);
    putU32(out, SAMPLE_RATE * 2);
    putU16(out, 2);
    putU16(out, 16);
    out.write("data", 4);
    putU32(out, dataSize);
}

}  // namespace

void writeWav(const std::string& path, SampleStream& stream) {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        throw FileError("cannot create output file: " + path);
    }

    // Размер пока неизвестен, заголовок перезаписывается в конце.
    putHeader(file, 0);

    std::vector<std::int16_t> samples(4096);
    std::vector<char> bytes(samples.size() * 2);
    std::uint64_t dataSize = 0;

    while (const std::size_t count = stream.read(samples.data(), samples.size())) {
        for (std::size_t i = 0; i < count; ++i) {
            const auto value = static_cast<std::uint16_t>(samples[i]);
            bytes[2 * i] = static_cast<char>(value & 0xFF);
            bytes[2 * i + 1] = static_cast<char>(value >> 8);
        }
        dataSize += count * 2;
        if (dataSize > 0xFFFFFFFFu - 36) {
            throw FileError("output is too large for WAV format: " + path);
        }
        if (!file.write(bytes.data(), static_cast<std::streamsize>(count * 2))) {
            throw FileError("cannot write output file: " + path);
        }
    }

    file.seekp(0);
    putHeader(file, static_cast<std::uint32_t>(dataSize));
    file.close();
    if (!file) {
        throw FileError("cannot write output file: " + path);
    }
}
