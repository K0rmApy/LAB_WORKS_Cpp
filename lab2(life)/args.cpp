#include "args.h"

namespace {
bool startsWith(const std::string &s, const std::string &prefix) {
    return s.rfind(prefix, 0) == 0;
}

int parseCount(const std::string &s, const std::string &opt) {
    size_t pos = 0;
    int value = 0;
    try {
        value = std::stoi(s, &pos);
    } catch (const std::exception &) {
        throw UsageError("Option " + opt + " expects a number, got '" + s + "'");
    }
    if (pos != s.size() || value < 0)
        throw UsageError("Option " + opt + " expects a non-negative integer, got '" + s + "'");
    return value;
}
}

Options parseArgs(int argc, char *argv[]) {
    Options opt;
    bool hasIter = false, hasOut = false;

    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];

        if (a == "-i" || a == "-o") {
            if (i + 1 >= argc) throw UsageError("Option " + a + " needs a value");
            const std::string value = argv[++i];
            if (a == "-i") { opt.iterations = parseCount(value, a); hasIter = true; }
            else           { opt.outputFile = value;                hasOut = true; }
        } else if (startsWith(a, "--iterations=")) {
            opt.iterations = parseCount(a.substr(13), "--iterations");
            hasIter = true;
        } else if (startsWith(a, "--output=")) {
            opt.outputFile = a.substr(9);
            hasOut = true;
        } else if (!a.empty() && a[0] == '-') {
            throw UsageError("Unknown option: " + a);
        } else {
            if (!opt.inputFile.empty()) throw UsageError("Only one input file is allowed");
            opt.inputFile = a;
        }
    }

    if (hasIter != hasOut)
        throw UsageError("Offline mode needs both -i/--iterations and -o/--output");
    if (hasOut && opt.outputFile.empty())
        throw UsageError("Output file name is empty");
    opt.offline = hasIter;
    if (opt.offline && opt.inputFile.empty())
        throw UsageError("Offline mode needs an input file");
    return opt;
}

void printUsage(std::ostream &out) {
    out << "Usage:\n"
           "  life                          start with a built-in pattern\n"
           "  life <file>                   start interactive game from a file\n"
           "  life <file> -i N -o <out>     calculate N iterations, save to <out>\n"
           "                                (or --iterations=N --output=<out>)\n";
}
