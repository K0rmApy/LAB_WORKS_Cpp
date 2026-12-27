#include "fileparser.h"
#include <stdexcept>
#include <string>
#include <array>
#include <set>
#include <sstream>
#include <utility>

namespace {
constexpr int DEFAULT_WIDTH = 40;
constexpr int DEFAULT_HEIGHT = 20;

std::string trim(const std::string &s) {
    const size_t b = s.find_first_not_of(" \t");
    if (b == std::string::npos) return "";
    const size_t e = s.find_last_not_of(" \t");
    return s.substr(b, e - b + 1);
}
}

Universe FileParser::parse() {
    std::string line;
    size_t row = 1;
    if (!std::getline(in, line)) throw std::runtime_error("File is empty");
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "#Life 1.06")
        throw std::runtime_error("Line 1: wrong file header, expected '#Life 1.06'");

    std::string game_name;
    int width = DEFAULT_WIDTH, height = DEFAULT_HEIGHT;
    bool has_name = false, has_rules = false, has_size = false;
    std::array<bool, 9> birth{}, survival{};
    std::set<std::pair<int, int>> field;

    while (std::getline(in, line)) {
        row++;
        const std::string where = "Line " + std::to_string(row) + ": ";
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        if (line[0] == '#') {
            const char id = line.size() > 1 ? line[1] : ' ';
            switch (id) {
                case 'N': {
                    const std::string n = line.size() > 2 ? trim(line.substr(2)) : "";
                    if (n.empty()) {
                        warnings.push_back(where + "empty universe name, ignored");
                        break;
                    }
                    if (has_name) warnings.push_back(where + "universe name set twice, using the last one");
                    game_name = n;
                    has_name = true;
                    break;
                }
                case 'R': {
                    const std::string r = line.size() > 2 ? trim(line.substr(2)) : "";
                    const size_t border = r.find('/');
                    if (r.size() < 3 || r[0] != 'B' || border == std::string::npos ||
                        border + 1 >= r.size() || r[border + 1] != 'S')
                        throw std::runtime_error(where + "rule must look like '#R B3/S23'");
                    std::array<bool, 9> b{}, s{};
                    for (size_t i = 1; i < border; ++i) {
                        if (r[i] < '0' || r[i] > '8')
                            throw std::runtime_error(where + "bad digit '" + std::string(1, r[i]) +
                                "' in B part (allowed 0-8)");
                        b[r[i] - '0'] = true;
                    }
                    for (size_t i = border + 2; i < r.size(); ++i) {
                        if (r[i] < '0' || r[i] > '8')
                            throw std::runtime_error(where + "bad digit '" + std::string(1, r[i]) +
                                "' in S part (allowed 0-8)");
                        s[r[i] - '0'] = true;
                    }
                    if (has_rules) warnings.push_back(where + "rule set twice, using the last one");
                    birth = b;
                    survival = s;
                    has_rules = true;
                    break;
                }
                case 'S': {
                    std::istringstream iss(line.substr(2));
                    int w, h;
                    std::string extra;
                    if (!(iss >> w >> h) || (iss >> extra))
                        throw std::runtime_error(where + "size must look like '#S width height'");
                    if (w < Universe::MIN_SIZE || w > Universe::MAX_SIZE ||
                        h < Universe::MIN_SIZE || h > Universe::MAX_SIZE)
                        throw std::runtime_error(where + "field size must be between " +
                            std::to_string(Universe::MIN_SIZE) + " and " +
                            std::to_string(Universe::MAX_SIZE) + " in each dimension");
                    if (has_size) warnings.push_back(where + "size set twice, using the last one");
                    width = w;
                    height = h;
                    has_size = true;
                    break;
                }
                default:
                    warnings.push_back(where + "unknown comment, ignored");
            }
        } else {
            std::istringstream iss(line);
            int x, y;
            if (!(iss >> x >> y))
                throw std::runtime_error(where + "expected two integers 'x y'");
            std::string extra;
            if (iss >> extra) warnings.push_back(where + "extra data after coordinates, ignored");
            if (!field.insert({x, y}).second)
                warnings.push_back(where + "duplicate cell (" + std::to_string(x) + ", " +
                    std::to_string(y) + ")");
        }
    }

    if (!has_name) {
        warnings.push_back("No universe name, using 'Unnamed'");
        game_name = "Unnamed";
    }
    if (!has_rules) {
        warnings.push_back("No rule, using B3/S23");
        birth[3] = true;
        survival[2] = survival[3] = true;
    }
    if (!has_size)
        warnings.push_back("No field size (#S width height), using " +
            std::to_string(width) + "x" + std::to_string(height));

    // Клетки вне поля заворачиваются по тору - сообщим об этом
    std::set<std::pair<int, int>> wrapped;
    size_t outside = 0;
    for (const auto &[x, y] : field) {
        if (x < 0 || x >= width || y < 0 || y >= height) ++outside;
        wrapped.insert({((x % width) + width) % width, ((y % height) + height) % height});
    }
    if (outside > 0)
        warnings.push_back(std::to_string(outside) + " cell(s) lie outside the " +
            std::to_string(width) + "x" + std::to_string(height) +
            " field and were wrapped around (use '#S width height' to enlarge it)");
    if (wrapped.size() < field.size())
        warnings.push_back(std::to_string(field.size() - wrapped.size()) +
            " cell(s) coincide with others after wrapping");

    const Rules rules(birth, survival);
    return Universe(game_name, rules, width, height, field);
}

FileParser::FileParser(std::istream &in) : in(in) {}

const std::vector<std::string> &FileParser::getWarnings() const { return warnings; }

std::istream &operator>>(std::istream &in, Universe &u) {
    FileParser parser(in);
    Universe tmp = parser.parse();          // при ошибке формата бросает исключение, u не меняется
    tmp.warnings = parser.getWarnings();
    u = std::move(tmp);
    return in;
}