#pragma once

#include <memory>
#include <vector>

#include "common/sample_stream.h"

// Каждый конвертер сам является потоком: берёт сэмплы из входного и изменяет их.

// Тишина в интервале [begin, end) сэмплов.
class MuteConverter : public SampleStream {
public:
    MuteConverter(std::unique_ptr<SampleStream> input, std::uint64_t begin, std::uint64_t end);
    std::size_t read(std::int16_t* buffer, std::size_t count) override;

private:
    std::unique_ptr<SampleStream> input_;
    std::uint64_t begin_;
    std::uint64_t end_;
    std::uint64_t position_ = 0;
};

// Смешивает основной поток с дополнительным, начиная с сэмпла start.
class MixConverter : public SampleStream {
public:
    MixConverter(std::unique_ptr<SampleStream> input, std::unique_ptr<SampleStream> extra,
                 std::uint64_t start);
    std::size_t read(std::int16_t* buffer, std::size_t count) override;

private:
    std::unique_ptr<SampleStream> input_;
    std::unique_ptr<SampleStream> extra_;
    std::uint64_t start_;
    std::uint64_t position_ = 0;
    std::vector<std::int16_t> extraBuffer_;
};

// Эхо: к каждому сэмплу добавляется ослабленный сэмпл, бывший delay сэмплов назад.
class EchoConverter : public SampleStream {
public:
    EchoConverter(std::unique_ptr<SampleStream> input, std::size_t delay, int decayPercent);
    std::size_t read(std::int16_t* buffer, std::size_t count) override;

private:
    std::unique_ptr<SampleStream> input_;
    std::vector<std::int16_t> history_;  // кольцевой буфер длиной delay
    std::size_t index_ = 0;
    int decayPercent_;
};
