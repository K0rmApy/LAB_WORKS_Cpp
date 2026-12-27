#include <algorithm>
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <vector>

class Stat {
private:
    std::map<std::string, int> vocabulary;
    int total_words = 0;

    static bool isWordChar(const unsigned char ch) {
        if ((ch >= 'a' && ch <= 'z') ||
            (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9')) {
            return true;
        }
        if (ch >= 128) { return true; }
        return false;
    }

    void statistic(std::ifstream &input_file) {
        std::string line;
        std::string word;
        while (std::getline(input_file, line)) {
            for (const char c: line) {
                if (isWordChar(static_cast<unsigned char>(c))) {
                    word += c;
                } else {
                    if (!word.empty()) {
                        vocabulary[word]++;
                        total_words++;
                        word.clear();
                    }
                }
            }
            if (!word.empty()) {
                vocabulary[word]++;
                total_words++;
                word.clear();
            }
        }
    }

public:
    explicit Stat(const std::string &filename) {
        std::ifstream input_file(filename);
        if (!input_file.is_open()) { throw std::runtime_error("Cannot open input file: " + filename); }
        statistic(input_file);
    }

    [[nodiscard]] std::pair<const std::map<std::string, int>&, int> getStat() const {
        return {vocabulary, total_words};
    };
};


class CsvWriter {
private:
    static bool comparator(const std::pair<const std::string, int> *a, const std::pair<const std::string, int> *b) {
        if (a->second != b->second) return a->second > b->second;
        return a->first < b->first;
    }

    static void writeToFile(const std::vector<const std::pair<const std::string, int>*> &s_voc,
        const std::string &filename, const int amo_of_w) {
        std::ofstream output_file(filename);
        if (!output_file.is_open()) { throw std::runtime_error("Cannot open output file: " + filename); }
        output_file << "Word,Count,Percentage\n";
        for (const std::pair<const std::string, int> *word: s_voc) {
            const double percentage = (static_cast<double>(word->second) / amo_of_w) * 100.0;
            output_file << word->first << "," << word->second << "," << percentage << "%\n";
        }
    }

public:
    explicit CsvWriter(const std::pair<const std::map<std::string, int>, int> &statistic, const std::string &filename) {
        std::vector<const std::pair<const std::string, int>*> sorted_voc;
        sorted_voc.reserve(statistic.first.size());
        for (const std::pair<const std::string, int> &word: statistic.first) {
            sorted_voc.push_back(&word);
        }
        std::sort(sorted_voc.begin(), sorted_voc.end(), comparator);
        writeToFile(sorted_voc, filename, statistic.second);
    }
};


int main(const int argc, char *argv[]) {
    if (argc != 3) {
        std::cout << "Wrong params: " << argc - 1 << std::endl;
        return 1;
    }
    try {
        const Stat statistic(argv[1]);
        const CsvWriter writer(statistic.getStat(), argv[2]);
    } catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
        return 1;
    }
    return 0;
}
