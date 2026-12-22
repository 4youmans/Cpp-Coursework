#include "course/course.hpp"
#include "course/input.hpp"

#include <algorithm>
#include <array>
#include <numeric>
#include <string_view>
#include <utility>

namespace course::lessons {
namespace {
using Transform = std::int64_t (*)(std::int64_t);
using Predicate = bool (*)(std::int64_t);

std::int64_t negate(std::int64_t x) { return -x; }
std::int64_t magnitude(std::int64_t x) { return x < 0 ? -x : x; }
std::int64_t increment(std::int64_t x) { return x + 1; }
bool even(std::int64_t x) { return x % 2 == 0; }
bool positive(std::int64_t x) { return x > 0; }
bool negative(std::int64_t x) { return x < 0; }

template<class Function, std::size_t N>
Function lookup(const std::array<std::pair<std::string_view, Function>, N>& entries,
                std::string_view name) {
    for (const auto& [key, function] : entries) if (key == name) return function;
    return nullptr;
}

void dispatch(std::istream& in, std::ostream& out) {
    static const std::array<std::pair<std::string_view, Transform>, 3> transforms{{
        {"neg", negate}, {"abs", magnitude}, {"inc", increment}
    }};
    static const std::array<std::pair<std::string_view, Predicate>, 3> predicates{{
        {"even", even}, {"positive", positive}, {"negative", negative}
    }};
    auto data = values(in);
    const auto commands = count(in);
    for (std::size_t i = 0; i < commands; ++i) {
        const auto command = token(in);
        if (command == "map") {
            const auto operation = lookup(transforms, token(in));
            if (!operation) { out << "INVALID\n"; continue; }
            std::transform(data.begin(), data.end(), data.begin(), operation);
            out << "OK\n";
        } else if (command == "count") {
            const auto predicate = lookup(predicates, token(in));
            if (!predicate) { out << "INVALID\n"; continue; }
            out << std::count_if(data.begin(), data.end(), predicate) << '\n';
        } else if (command == "stats") {
            if (data.empty()) { out << "EMPTY\n"; continue; }
            const auto [low, high] = std::minmax_element(data.begin(), data.end());
            const auto sum = std::accumulate(data.begin(), data.end(), std::int64_t{0});
            out << "min=" << *low << " max=" << *high << " sum=" << sum << '\n';
        } else if (command == "show") {
            if (data.empty()) out << "EMPTY\n";
            else write_values(out, data);
        } else if (command == "set") {
            const auto index = integer(in);
            const auto value = integer(in);
            if (index < 0 || static_cast<std::size_t>(index) >= data.size()) out << "INVALID\n";
            else { data[static_cast<std::size_t>(index)] = value; out << "OK\n"; }
        } else if (command == "swap") {
            const auto a = integer(in);
            const auto b = integer(in);
            if (a < 0 || b < 0 || static_cast<std::size_t>(a) >= data.size() ||
                static_cast<std::size_t>(b) >= data.size()) out << "INVALID\n";
            else {
                std::swap(data[static_cast<std::size_t>(a)], data[static_cast<std::size_t>(b)]);
                out << "OK\n";
            }
        } else {
            out << "INVALID\n";
        }
    }
}
}

const std::vector<Exercise>& dispatcher() {
    static const std::vector<Exercise> tasks = {
        {"Диспетчер преобразований и предикатов", dispatch},
    };
    return tasks;
}
}
