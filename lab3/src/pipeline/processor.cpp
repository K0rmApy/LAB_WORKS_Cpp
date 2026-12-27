#include "pipeline/processor.h"

#include <filesystem>

#include "common/errors.h"
#include "converters/factory.h"
#include "pipeline/config_parser.h"
#include "wav/wav_reader.h"
#include "wav/wav_writer.h"

namespace {

class WavStreamProvider : public StreamProvider {
public:
    explicit WavStreamProvider(const std::vector<std::string>& paths) : paths_(paths) {}

    std::unique_ptr<SampleStream> open(std::size_t index) const override {
        if (index < 1 || index > paths_.size()) {
            throw ConverterArgumentError("there is no input file $" + std::to_string(index));
        }
        return std::make_unique<WavReader>(paths_[index - 1]);
    }

private:
    const std::vector<std::string>& paths_;
};

const ConverterFactory& findFactory(const std::string& name) {
    for (const auto& factory : converterFactories()) {
        if (factory->name() == name) {
            return *factory;
        }
    }
    throw UnknownConverterError("unknown converter '" + name + "'");
}

// Запись в один из входных файлов уничтожила бы его ещё до чтения.
void checkNotSameFile(const std::string& output, const std::string& input) {
    std::error_code error;
    if (std::filesystem::equivalent(output, input, error)) {
        throw ArgumentError("output file must differ from input files: " + output);
    }
}

}  // namespace

void process(const std::string& configPath, const std::string& outputPath,
             const std::vector<std::string>& inputPaths) {
    checkNotSameFile(outputPath, configPath);
    for (const auto& path : inputPaths) {
        checkNotSameFile(outputPath, path);
        WavReader check(path);  // все входные файлы проверяются заранее
    }

    const WavStreamProvider streams(inputPaths);
    std::unique_ptr<SampleStream> stream = streams.open(1);

    for (const ConfigEntry& entry : ConfigParser(configPath).parse()) {
        const std::string where = configPath + ", line " + std::to_string(entry.line) + ": ";
        try {
            stream = findFactory(entry.name).create(entry.args, std::move(stream), streams);
        } catch (const UnknownConverterError& e) {
            throw UnknownConverterError(where + e.what());
        } catch (const ConverterArgumentError& e) {
            throw ConverterArgumentError(where + e.what());
        }
    }

    writeWav(outputPath, *stream);
}
