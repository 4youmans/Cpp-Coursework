#include "course/course.hpp"
#include "course/loading_bay.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {
std::string unescape(const std::string& text) {
    std::string result;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] != '\\') { result += text[i]; continue; }
        if (++i == text.size()) throw std::runtime_error("unfinished escape");
        switch (text[i]) {
            case 'n': result += '\n'; break;
            case 'r': result += '\r'; break;
            case 't': result += '\t'; break;
            case '\\': result += '\\'; break;
            default: throw std::runtime_error("unknown escape");
        }
    }
    return result;
}

std::vector<std::string> fields(const std::string& line) {
    std::vector<std::string> result;
    std::size_t start = 0;
    for (;;) {
        const auto end = line.find('\t', start);
        result.push_back(line.substr(start, end - start));
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return result;
}

std::string type_sizes() {
    std::ostringstream out;
    out << "int=42 bytes=" << sizeof(int) << '\n'
        << "short=12 bytes=" << sizeof(short) << '\n'
        << "long_long=8000000000 bytes=" << sizeof(long long) << '\n'
        << "unsigned=30 bytes=" << sizeof(unsigned int) << '\n'
        << "float=0.5 bytes=" << sizeof(float) << '\n'
        << "double=1.75 bytes=" << sizeof(double) << '\n'
        << "char=C bytes=" << sizeof(char) << '\n'
        << "bool=true bytes=" << sizeof(bool) << '\n';
    return out.str();
}

bool same_bay(const std::string& input) {
    std::istringstream a(input), b(input);
    std::ostringstream x, y;
    course::run_bay(a, x);
    course::run_legacy_bay(b, y);
    return x.str() == y.str();
}

bool generated_bays() {
    std::mt19937 random(8192);
    const std::string commands[] = {"add", "take", "peek", "list", "other"};
    for (int trial = 0; trial < 100; ++trial) {
        std::ostringstream input;
        input << 1 + random() % 8 << " 80 ";
        for (int i = 0; i < 80; ++i) {
            const auto& command = commands[random() % 5];
            input << command << ' ';
            if (command == "add") input << 1 + random() % 12 << ' ';
        }
        if (!same_bay(input.str())) return false;
    }
    return true;
}
}

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Expected path to cases.tsv\n"; return 1; }
    std::ifstream file(argv[1]);
    if (!file) { std::cerr << "Cannot open " << argv[1] << '\n'; return 1; }
    std::map<std::pair<std::string, int>, bool> covered;
    int total = 0, failures = 0, line_number = 0;
    std::string line;
    while (std::getline(file, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.front() == '#') continue;
        const auto row = fields(line);
        if (row.size() != 5) { std::cerr << "Bad fixture at " << line_number << '\n'; ++failures; continue; }
        try {
            const auto number = std::stoi(row[1]);
            const auto expected_code = std::stoi(row[2]);
            const auto input = unescape(row[3]);
            const auto expected = row[4] == "@types" ? type_sizes() : unescape(row[4]);
            std::istringstream in(input);
            std::ostringstream out;
            const auto code = course::execute(row[0], number, in, out);
            ++total;
            if (code != expected_code || out.str() != expected) {
                ++failures;
                std::cerr << row[0] << '/' << number << " line " << line_number
                          << " code=" << code << " expected_code=" << expected_code
                          << "\nactual=" << std::quoted(out.str())
                          << "\nexpected=" << std::quoted(expected) << '\n';
            }
            if (expected_code == 0) covered[{row[0], number}] = true;
            if (row[0] == "refactoring" && expected_code == 0 && !same_bay(input)) {
                ++failures;
                std::cerr << "Legacy and refactored output differ at line " << line_number << '\n';
            }
        } catch (const std::exception& e) {
            ++failures;
            std::cerr << "Fixture " << line_number << ": " << e.what() << '\n';
        }
    }
    std::size_t exercises = 0;
    for (const auto& module : course::catalog()) {
        for (std::size_t i = 0; i < module.exercises.size(); ++i) {
            ++exercises;
            if (!covered[{std::string(module.id), static_cast<int>(i + 1)}]) {
                ++failures;
                std::cerr << "Missing successful fixture: " << module.id << '/' << i + 1 << '\n';
            }
        }
    }
    if (!generated_bays()) { ++failures; std::cerr << "Generated bay comparison failed\n"; }
    std::cout << total << " cases, " << exercises << " exercises, "
              << failures << " failures\n";
    return failures == 0 ? 0 : 1;
}
