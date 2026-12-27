#ifndef LAB2_LIFE__GAME_H
#define LAB2_LIFE__GAME_H

#include <iostream>
#include <string>
#include <sstream>
#include "gamesets.h"
#include "consoleview.h"

class Game {
private:
    Universe &universe;
    const ConsoleView &view;
    std::istream &in;
    std::ostream &out;

    bool execute(const std::string &line);   // false = завершить игру
    void printHelp() const;
    void cmdTick(std::istringstream &args);
    void cmdDump(std::istringstream &args);
    void cmdLoad(std::istringstream &args);

public:
    Game(Universe &universe, const ConsoleView &view, std::istream &in, std::ostream &out);
    void run();
};

#endif //LAB2_LIFE__GAME_H