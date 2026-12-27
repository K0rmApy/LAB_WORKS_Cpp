#include "converters/converters.h"

#include <algorithm>

MuteConverter::MuteConverter(std::unique_ptr<SampleStream> input, std::uint64_t begin,
                             std::uint64_t end)
    : input_(std::move(input)), begin_(begin), end_(end) {}

std::size_t MuteConverter::read(std::int16_t* buffer, std::size_t count) {
    const std::size_t got = input_->read(buffer, count);
    for (std::size_t i = 0; i < got; ++i, ++position_) {
        if (position_ >= begin_ && position_ < end_) {
            buffer[i] = 0;
        }
    }
    return got;
}

MixConverter::MixConverter(std::unique_ptr<SampleStream> input, std::unique_ptr<SampleStream> extra,
                           std::uint64_t start)
    : input_(std::move(input)), extra_(std::move(extra)), start_(start) {}

std::size_t MixConverter::read(std::int16_t* buffer, std::size_t count) {
    const std::size_t got = input_->read(buffer, count);

    // Сколько сэмплов этого блока идёт до места вставки.
    std::size_t offset = 0;
    if (position_ < start_) {
        offset = static_cast<std::size_t>(std::min<std::uint64_t>(start_ - position_, got));
    }
    position_ += got;

    extraBuffer_.resize(got - offset);
    std::size_t mixed = 0;
    while (mixed < extraBuffer_.size()) {
        const std::size_t part =
            extra_->read(extraBuffer_.data() + mixed, extraBuffer_.size() - mixed);
        if (part == 0) {
            break;
        }
        mixed += part;
    }

    for (std::size_t i = 0; i < mixed; ++i) {
        const int sum = buffer[offset + i] + extraBuffer_[i];
        buffer[offset + i] = static_cast<std::int16_t>(sum / 2);
    }
    return got;
}

EchoConverter::EchoConverter(std::unique_ptr<SampleStream> input, std::size_t delay,
                             int decayPercent)
    : input_(std::move(input)), history_(delay, 0), decayPercent_(decayPercent) {}

std::size_t EchoConverter::read(std::int16_t* buffer, std::size_t count) {
    const std::size_t got = input_->read(buffer, count);
    for (std::size_t i = 0; i < got; ++i) {
        const std::int16_t current = buffer[i];
        const int value = current + history_[index_] * decayPercent_ / 100;
        buffer[i] = static_cast<std::int16_t>(std::clamp(value, -32768, 32767));
        history_[index_] = current;
        index_ = (index_ + 1) % history_.size();
    }
    return got;
}
