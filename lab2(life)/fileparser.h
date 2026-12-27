#ifndef LAB2_LIFE__FILEPARSER_H
#define LAB2_LIFE__FILEPARSER_H

#include <istream>
#include <string>
#include <vector>
#include "gamesets.h"

// Разбирает поток в формате Life 1.06. Сам поток не открывает:
// файл открывает вызывающий код (main), а парсер работает с любым istream.
class FileParser {
private:
    std::istream &in;
    std::vector<std::string> warnings;
public:
    explicit FileParser(std::istream &in);
    Universe parse();
    const std::vector<std::string> &getWarnings() const;
};

#endif //LAB2_LIFE__FILEPARSER_H
