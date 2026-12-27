#ifndef LAB2_LIFE__ARGS_H
#define LAB2_LIFE__ARGS_H

#include <ostream>
#include <stdexcept>
#include <string>

struct Options {
    std::string inputFile;
    std::string outputFile;
    int iterations = 0;
    bool offline = false;
};

class UsageError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

Options parseArgs(int argc, char *argv[]);
void printUsage(std::ostream &out);

#endif //LAB2_LIFE__ARGS_H