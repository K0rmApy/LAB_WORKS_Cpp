#include "game.h"
#include <sstream>
#include <fstream>
#include <utility>

Game::Game(Universe &universe, const ConsoleView &view, std::istream &in, std::ostream &out)
    : universe(universe), view(view), in(in), out(out) {}

void Game::run() {
    view.print(universe);
    printHelp();
    std::string line;
    while (true) {
        out << "> " << std::flush;
        if (!std::getline(in, line)) break;
        if (!execute(line)) break;
    }
}

bool Game::execute(const std::string &line) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) return true;
    if (cmd == "exit") return false;
    if (cmd == "help") printHelp();
    else if (cmd == "tick" || cmd == "t") cmdTick(iss);
    else if (cmd == "dump") cmdDump(iss);
    else if (cmd == "load") cmdLoad(iss);
    else {
        out << "Unknown command: '" << cmd << "'\n";
        printHelp();
    }
    return true;
}

void Game::cmdTick(std::istringstream &args) {
    int n = 1;
    std::string extra;
    if (args >> std::ws, !args.eof()) {
        if (!(args >> n) || n <= 0 || (args >> extra)) {
            out << "Error: tick expects a positive integer\n";
            printHelp();
            return;
        }
    }
    universe.tick(n);
    view.print(universe);
}

void Game::cmdDump(std::istringstream &args) {
    std::string filename, extra;
    if (!(args >> filename) || (args >> extra)) {
        out << "Error: dump expects exactly one file name\n";
        printHelp();
        return;
    }
    std::ofstream file(filename);
    if (!file.is_open()) {
        out << "Error: Can't open file for writing: " << filename << '\n';
        return;
    }
    file << universe;                      // сохранение через оператор <<
    if (!file) {
        out << "Error: Error while writing file: " << filename << '\n';
        return;
    }
    out << "Saved to " << filename << '\n';
}

void Game::cmdLoad(std::istringstream &args) {
    std::string filename, extra;
    if (!(args >> filename) || (args >> extra)) {
        out << "Error: load expects exactly one file name\n";
        printHelp();
        return;
    }
    std::ifstream file(filename);
    if (!file.is_open()) {
        out << "Error: Can't open file " << filename << '\n';
        return;
    }
    Universe loaded;
    try {
        file >> loaded;                    // загрузка через оператор >>
    } catch (const std::exception &e) {
        out << "Error: " << e.what() << "\nCurrent universe is unchanged\n";
        return;
    }
    universe = std::move(loaded);          // подменяем текущую вселенную только при успехе
    view.print(universe);
    // предупреждения печатаем после поля, иначе очистка экрана их сотрёт
    for (const auto &w : universe.getWarnings()) out << "Warning: " << w << '\n';
}

void Game::printHelp() const {
    out << "Commands:\n"
           "  tick [n]       (or t [n])  - calculate n iterations (default 1) and print\n"
           "  dump <file>    - save the universe to a file\n"
           "  load <file>    - load a universe from a file (the current one is replaced)\n"
           "  help           - show this help\n"
           "  exit           - quit the game\n";
}