#include "gamesets.h"
#include <stdexcept>
#include <utility>
#include <ostream>

Rules::Rules(const std::array<bool, 9> &b, const std::array<bool, 9> &s) : birth(b), survival(s) {}

bool Rules::nextState(const bool alive, const int neighbors) const {
    return alive ? survival[neighbors] : birth[neighbors];
}

std::string Rules::toString() const {
    std::string s = "B";
    for (int i = 0; i < 9; ++i)
        if (birth[i]) s += static_cast<char>('0' + i);
    s += "/S";
    for (int i = 0; i < 9; ++i)
        if (survival[i]) s += static_cast<char>('0' + i);
    return s;
}

namespace {
int checkedSize(const int value, const char *what) {
    if (value < Universe::MIN_SIZE || value > Universe::MAX_SIZE)
        throw std::invalid_argument(std::string("Field ") + what + " must be between " +
            std::to_string(Universe::MIN_SIZE) + " and " + std::to_string(Universe::MAX_SIZE) +
            ", got " + std::to_string(value));
    return value;
}

Rules classicRules() {
    std::array<bool, 9> b{}, s{};
    b[3] = true;
    s[2] = s[3] = true;
    return Rules(b, s);
}
}

Universe::Universe() : Universe("Unnamed", classicRules(), 40, 20, {}) {}

Universe::Universe(const std::string &name, const Rules &rules, const int width,
    const int height, const std::set<std::pair<int, int>> &field) :
    name(name),
    rules(rules),
    width(checkedSize(width, "width")),
    height(checkedSize(height, "height")),
    iteration(0),
    current_board(static_cast<size_t>(width) * height, 0),
    next_board(static_cast<size_t>(width) * height, 0) {
    for (const auto &[x, y] : field) {
        const int wx = ((x % width) + width) % width;
        const int wy = ((y % height) + height) % height;
        current_board[wy * width + wx] = 1;
    }
}

bool Universe::isAlive(const int x, const int y) const {
    const int wx = ((x % width) + width) % width;
    const int wy = ((y % height) + height) % height;
    return current_board[wy * width + wx];
}

int Universe::countNeighbors(const int x, const int y) const {
    int n = 0;
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx)
            if (dx != 0 || dy != 0)
                n += isAlive(x + dx, y + dy);
    return n;
}

void Universe::step() {
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            next_board[y * width + x] =
                rules.nextState(current_board[y * width + x], countNeighbors(x, y));
    std::swap(current_board, next_board);
    ++iteration;
}

void Universe::tick(const int n) {
    for (int i = 0; i < n; ++i) step();
}

std::ostream &operator<<(std::ostream &out, const Universe &u) {
    out << "#Life 1.06\n"
        << "#N " << u.getName() << '\n'
        << "#R " << u.getRules().toString() << '\n'
        << "#S " << u.getWidth() << ' ' << u.getHeight() << '\n';

    for (int y = 0; y < u.getHeight(); ++y)
        for (int x = 0; x < u.getWidth(); ++x)
            if (u.isAlive(x, y))
                out << x << ' ' << y << '\n';
    return out;
}