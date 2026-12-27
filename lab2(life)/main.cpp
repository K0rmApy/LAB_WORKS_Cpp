#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "args.h"
#include "consoleview.h"
#include "game.h"

// Встроенная демонстрация: глайдер, мигалка, блок и лёгкий космический корабль
static Universe makeDefaultUniverse() {
    const Rules rules({false, false, false, true, false, false, false, false, false},   // B3
                      {false, false, true, true, false, false, false, false, false});   // S23
    const std::set<std::pair<int, int>> cells = {
        {1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2},                              // глайдер
        {20, 3}, {21, 3}, {22, 3},                                           // мигалка
        {30, 8}, {31, 8}, {30, 9}, {31, 9},                                  // блок
        {6, 13}, {9, 13}, {5, 14}, {5, 15}, {9, 15}, {5, 16}, {6, 16}, {7, 16}, {8, 16}  // LWSS
    };
    return Universe("Demo: glider, blinker, block, spaceship", rules, 40, 20, cells);
}

static Universe loadUniverse(const std::string &path, std::vector<std::string> &warnings) {
    std::ifstream file(path);
    if (!file.is_open()) throw std::runtime_error("Can't open file " + path);
    Universe universe;
    file >> universe;                      // загрузка через оператор >>
    warnings = universe.getWarnings();
    return universe;
}

static void saveUniverse(const Universe &universe, const std::string &path) {
    std::ofstream file(path);
    if (!file.is_open()) throw std::runtime_error("Can't open file for writing: " + path);
    file << universe;                      // сохранение через оператор <<
    if (!file) throw std::runtime_error("Error while writing file: " + path);
}

int main(int argc, char *argv[]) {
    try {
        const Options opt = parseArgs(argc, argv);
        std::vector<std::string> warnings;
        Universe universe = opt.inputFile.empty() ? makeDefaultUniverse()
                                                  : loadUniverse(opt.inputFile, warnings);

        if (opt.offline) {
            for (const auto &w : warnings) std::cerr << "Warning: " << w << '\n';
            universe.tick(opt.iterations);
            saveUniverse(universe, opt.outputFile);
            return 0;
        }

        // Экран очищается при каждой перерисовке, поэтому предупреждения
        // показываем до игры и ждём Enter, иначе их не успеют прочитать
        if (!warnings.empty()) {
            for (const auto &w : warnings) std::cout << "Warning: " << w << '\n';
            std::cout << "\nPress Enter to start..." << std::flush;
            std::string dummy;
            std::getline(std::cin, dummy);
        }

        const ConsoleView view(std::cout, true);
        Game game(universe, view, std::cin, std::cout);
        game.run();
    } catch (const UsageError &e) {
        std::cerr << "Error: " << e.what() << "\n\n";
        printUsage(std::cerr);
        return 2;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}