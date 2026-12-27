#include "consoleview.h"

ConsoleView::ConsoleView(std::ostream &out, const bool clearScreen,
                         const char alive, const char dead)
    : out(out), clearScreen(clearScreen), aliveChar(alive), deadChar(dead) {}

void ConsoleView::clear() const {
    out << "\033[2J\033[H" << std::flush;
}

void ConsoleView::print(const Universe &universe) const {
    if (clearScreen) clear();
    out << "Universe: " << universe.getName() << '\n'
        << "Rule: " << universe.getRules().toString() << '\n'
        << "Iteration: " << universe.getIteration() << '\n'
        << "Size: " << universe.getWidth() << 'x' << universe.getHeight() << '\n';

    for (int y = 0; y < universe.getHeight(); ++y) {
        for (int x = 0; x < universe.getWidth(); ++x)
            out << (universe.isAlive(x, y) ? aliveChar : deadChar) << ' ';
        out << '\n';
    }
    out << std::flush;
}
