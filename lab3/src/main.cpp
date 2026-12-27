#include <iostream>
#include <string>
#include <vector>

#include "common/errors.h"
#include "converters/factory.h"
#include "pipeline/processor.h"

namespace {

    const char* const USAGE =
        "sound_processor [-h] [-c config.txt output.wav input1.wav [input2.wav ...]]";

    void printHelp() {
        std::cout << "Использование: " << USAGE << "\n\n"
                  << "  -h  показать эту справку\n"
                  << "  -c  обработать input1.wav по конфигурации и записать output.wav\n\n"
                  << "Формат файлов: WAV, PCM, моно, 16 бит, 44100 Гц.\n"
                  << "Каждая строка конфигурации - один конвертер, строки с # - комментарии.\n\n"
                  << "Конвертеры:\n";
        for (const auto& factory : converterFactories()) {
            std::cout << "\n  " << factory->help() << '\n';
        }
    }

}

int main(const int argc, char* argv[]) {
    try {
        const std::vector<std::string> args(argv + 1, argv + argc);
        if (args.size() == 1 && args[0] == "-h") {
            printHelp();
            return 0;
        }
        if (args.size() < 4 || args[0] != "-c") {
            throw ArgumentError(std::string("wrong arguments\nusage: ") + USAGE);
        }
        process(args[1], args[2], {args.begin() + 3, args.end()});
        return 0;
    } catch (const SoundProcessorError& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return e.exitCode();
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return 100;
    }
}
