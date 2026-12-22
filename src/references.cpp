#include "course/course.hpp"
#include "course/input.hpp"

#include <algorithm>
#include <string>
#include <utility>

namespace course::lessons {
namespace {

void alias(std::istream& in, std::ostream& out) {
    auto counter = integer(in);
    const auto delta = integer(in);
    auto& control = counter;
    const auto& display = counter;
    out << "before=" << display << '\n';
    control += delta;
    out << "after=" << display << '\n';
}

std::int64_t add_copy(std::int64_t value, std::int64_t delta) {
    value += delta;
    return value;
}
void add_reference(std::int64_t& value, std::int64_t delta) { value += delta; }

void copy_vs_reference(std::istream& in, std::ostream& out) {
    auto value = integer(in);
    const auto delta = integer(in);
    const auto copy = add_copy(value, delta);
    out << "copy=" << copy << " original=" << value << '\n';
    add_reference(value, delta);
    out << "reference=" << value << '\n';
}

void exchange(std::istream& in, std::ostream& out) {
    auto left = integer(in);
    auto right = integer(in);
    auto swap_refs = [](auto& a, auto& b) { std::swap(a, b); };
    swap_refs(left, right);
    out << left << ' ' << right << '\n';
}

bool divide_into(std::int64_t total, std::int64_t parts,
                 std::int64_t& quotient, std::int64_t& remainder) {
    if (parts == 0) return false;
    quotient = total / parts;
    remainder = total % parts;
    return true;
}

void split(std::istream& in, std::ostream& out) {
    const auto total = integer(in);
    const auto parts = integer(in);
    std::int64_t quotient{}, remainder{};
    if (!divide_into(total, parts, quotient, remainder)) out << "UNDEFINED\n";
    else out << "quotient=" << quotient << " remainder=" << remainder << '\n';
}

void shift_all(std::vector<std::int64_t>& samples, std::int64_t delta) {
    for (auto& sample : samples) sample += delta;
}
void shift(std::istream& in, std::ostream& out) {
    auto samples = values(in);
    const auto delta = integer(in);
    shift_all(samples, delta);
    write_values(out, samples);
}

void longest_label(const std::vector<std::string>& labels, std::ostream& out) {
    if (labels.empty()) { out << "EMPTY\n"; return; }
    const auto it = std::max_element(labels.cbegin(), labels.cend(),
        [](const auto& a, const auto& b) { return a.size() < b.size(); });
    out << *it << " length=" << it->size() << '\n';
}
void label_lengths(std::istream& in, std::ostream& out) {
    const auto n = count(in);
    std::vector<std::string> labels;
    labels.reserve(n);
    for (std::size_t i = 0; i < n; ++i) labels.push_back(token(in));
    longest_label(labels, out);
}
}

const std::vector<Exercise>& references() {
    static const std::vector<Exercise> tasks = {
        {"Две ссылки на счётчик", alias},
        {"Передача по значению и по ссылке", copy_vs_reference},
        {"Обмен значений через ссылки", exchange},
        {"Несколько выходных параметров", split},
        {"Изменение вектора по ссылке", shift},
        {"Чтение коллекции по const-ссылке", label_lengths},
    };
    return tasks;
}
}
