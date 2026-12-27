#ifndef LAB2_LIFE__GAMESETS_H
#define LAB2_LIFE__GAMESETS_H
#include <string>
#include <vector>
#include <array>
#include <set>
#include <utility>
#include <iosfwd>

class Rules {
private:
    std::array<bool, 9> birth;
    std::array<bool, 9> survival;
public:
    Rules(const std::array<bool, 9> &b, const std::array<bool, 9> &s);
    [[nodiscard]] bool nextState(bool alive, int neighbors) const;
    [[nodiscard]] std::string toString() const;
};

class Universe {
public:
    static constexpr int MIN_SIZE = 3;
    static constexpr int MAX_SIZE = 1000;

private:
    std::string name;
    Rules rules;
    int width, height;
    int iteration;
    std::vector<char> current_board, next_board;
    std::vector<std::string> warnings;   // предупреждения, собранные при чтении из потока

    [[nodiscard]] int countNeighbors(int x, int y) const;

    friend std::istream &operator>>(std::istream &in, Universe &u);
public:
    // (чтобы можно было написать: Universe u; in >> u;)
    Universe();

    Universe(const std::string &name, const Rules &rules, int width, int height,
        const std::set<std::pair<int, int>> &field);
    void step();
    void tick(int n = 1);
    [[nodiscard]] bool isAlive(int x, int y) const;
    [[nodiscard]] const std::string &getName() const { return name; }
    [[nodiscard]] const Rules &getRules() const { return rules; }
    [[nodiscard]] int getWidth() const { return width; }
    [[nodiscard]] int getHeight() const { return height; }
    [[nodiscard]] int getIteration() const { return iteration; }
    [[nodiscard]] const std::vector<std::string> &getWarnings() const { return warnings; }
};

std::ostream &operator<<(std::ostream &out, const Universe &u);
std::istream &operator>>(std::istream &in, Universe &u);

#endif //LAB2_LIFE__GAMESETS_H