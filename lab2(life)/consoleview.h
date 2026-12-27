#ifndef LAB2_LIFE__CONSOLEVIEW_H
#define LAB2_LIFE__CONSOLEVIEW_H

#include <ostream>
#include "gamesets.h"

class ConsoleView {
private:
    std::ostream &out;
    bool clearScreen;
    char aliveChar;
    char deadChar;

public:
    explicit ConsoleView(std::ostream &out, bool clearScreen = false,
                         char alive = '#', char dead = '.');
    void clear() const;
    void print(const Universe &universe) const;
};

#endif //LAB2_LIFE__CONSOLEVIEW_H
