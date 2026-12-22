#include "course/course.hpp"
#include "course/input.hpp"

#include <algorithm>
#include <memory>
#include <numeric>

namespace course::lessons {
namespace {

void below_limit(std::istream& in, std::ostream& out) {
    const auto n = count(in);
    const auto limit = integer(in);
    auto samples = std::make_unique<std::int64_t[]>(n);
    for (std::size_t i = 0; i < n; ++i) samples[i] = integer(in);
    std::size_t found = 0;
    std::int64_t sum = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (samples[i] < limit) { ++found; sum += samples[i]; }
    }
    out << "count=" << found << " sum=" << sum << '\n';
}

void even_sum(std::istream& in, std::ostream& out) {
    const auto samples = values(in);
    std::size_t n = 0;
    std::int64_t sum = 0;
    for (auto it = samples.cbegin(); it != samples.cend(); ++it) {
        if (*it % 2 == 0) { ++n; sum += *it; }
    }
    out << "count=" << n << " sum=" << sum << '\n';
}

void pointer_edit(std::istream& in, std::ostream& out) {
    auto samples = values(in);
    const auto position = integer(in);
    const auto delta = integer(in);
    if (position < 1 || static_cast<std::size_t>(position) > samples.size()) {
        out << "INVALID\n"; return;
    }
    auto* selected = samples.data() + (position - 1);
    *selected += delta;
    out << "values=";
    write_values(out, samples);
}

void append_and_sum(std::istream& in, std::ostream& out) {
    auto samples = values(in);
    const auto extra = integer(in);
    samples.push_back(extra);
    std::int64_t total = 0;
    for (auto it = samples.cbegin(); it != samples.cend(); ++it) total += *it;
    out << "values=";
    write_values(out, samples);
    out << "sum=" << total << '\n';
}
}

const std::vector<Exercise>& sequences() {
    static const std::vector<Exercise> tasks = {
        {"Динамический массив и порог", below_limit},
        {"Чётные значения через итератор", even_sum},
        {"Изменение элемента через указатель", pointer_edit},
        {"Добавление в вектор и обход итератором", append_and_sum},
    };
    return tasks;
}
}
