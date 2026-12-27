#include "converters/factory.h"

#include <charconv>

#include "common/errors.h"
#include "converters/converters.h"

namespace {

std::uint32_t parseNumber(const std::string& text) {
    std::uint32_t value = 0;
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    if (result.ec != std::errc() || result.ptr != end) {
        throw ConverterArgumentError("expected a non-negative integer, got '" + text + "'");
    }
    return value;
}

std::size_t parseStreamReference(const std::string& text) {
    if (text.size() < 2 || text[0] != '$') {
        throw ConverterArgumentError("expected a stream reference like $2, got '" + text + "'");
    }
    return parseNumber(text.substr(1));
}

std::uint64_t secondsToSamples(const std::string& text) {
    return static_cast<std::uint64_t>(parseNumber(text)) * SAMPLE_RATE;
}

class MuteFactory : public ConverterFactory {
public:
    std::string name() const override { return "mute"; }

    std::string help() const override {
        return "mute <start> <end>\n"
               "    Заглушает интервал времени.\n"
               "    start, end - начало и конец интервала в секундах (start <= end).";
    }

    std::unique_ptr<SampleStream> create(const std::vector<std::string>& args,
                                         std::unique_ptr<SampleStream> input,
                                         const StreamProvider&) const override {
        if (args.size() != 2) {
            throw ConverterArgumentError("mute expects 2 arguments");
        }
        const std::uint64_t begin = secondsToSamples(args[0]);
        const std::uint64_t end = secondsToSamples(args[1]);
        if (begin > end) {
            throw ConverterArgumentError("mute: start is greater than end");
        }
        return std::make_unique<MuteConverter>(std::move(input), begin, end);
    }
};

class MixFactory : public ConverterFactory {
public:
    std::string name() const override { return "mix"; }

    std::string help() const override {
        return "mix $<n> [start]\n"
               "    Смешивает поток с входным файлом номер n (усредняет сэмплы).\n"
               "    Длина результата равна длине основного потока.\n"
               "    start - место вставки в секундах, по умолчанию 0.";
    }

    std::unique_ptr<SampleStream> create(const std::vector<std::string>& args,
                                         std::unique_ptr<SampleStream> input,
                                         const StreamProvider& streams) const override {
        if (args.empty() || args.size() > 2) {
            throw ConverterArgumentError("mix expects 1 or 2 arguments");
        }
        const std::size_t index = parseStreamReference(args[0]);
        const std::uint64_t start = args.size() == 2 ? secondsToSamples(args[1]) : 0;
        return std::make_unique<MixConverter>(std::move(input), streams.open(index), start);
    }
};

class EchoFactory : public ConverterFactory {
public:
    std::string name() const override { return "echo"; }

    std::string help() const override {
        return "echo <delay> <decay>\n"
               "    Добавляет эхо. Длина потока не меняется.\n"
               "    delay - задержка в миллисекундах, от 1 до 10000.\n"
               "    decay - громкость эха в процентах, от 0 до 100.";
    }

    std::unique_ptr<SampleStream> create(const std::vector<std::string>& args,
                                         std::unique_ptr<SampleStream> input,
                                         const StreamProvider&) const override {
        if (args.size() != 2) {
            throw ConverterArgumentError("echo expects 2 arguments");
        }
        const std::uint32_t delayMs = parseNumber(args[0]);
        const std::uint32_t decay = parseNumber(args[1]);
        if (delayMs < 1 || delayMs > 10000) {
            throw ConverterArgumentError("echo: delay must be from 1 to 10000 ms");
        }
        if (decay > 100) {
            throw ConverterArgumentError("echo: decay must be from 0 to 100");
        }
        const std::size_t delay = static_cast<std::uint64_t>(delayMs) * SAMPLE_RATE / 1000;
        return std::make_unique<EchoConverter>(std::move(input), delay, static_cast<int>(decay));
    }
};

}  // namespace

const std::vector<std::unique_ptr<ConverterFactory>>& converterFactories() {
    static const auto factories = [] {
        std::vector<std::unique_ptr<ConverterFactory>> result;
        result.push_back(std::make_unique<MuteFactory>());
        result.push_back(std::make_unique<MixFactory>());
        result.push_back(std::make_unique<EchoFactory>());
        return result;
    }();
    return factories;
}
