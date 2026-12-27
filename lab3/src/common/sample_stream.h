#pragma once

#include <cstddef>
#include <cstdint>

constexpr std::uint32_t SAMPLE_RATE = 44100;

class SampleStream {
public:
    virtual ~SampleStream() = default;

    // Читает не более count сэмплов. Возвращает число прочитанных, 0 - конец потока.
    virtual std::size_t read(std::int16_t* buffer, std::size_t count) = 0;
};
