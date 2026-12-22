#include "course/course.hpp"
#include "course/input.hpp"

#include <cstddef>

namespace course::lessons {
namespace {

void select(std::istream& in, std::ostream& out) {
    auto a = integer(in);
    auto b = integer(in);
    const auto choice = integer(in);
    const auto delta = integer(in);
    std::int64_t* selected = nullptr;
    if (choice == 1) selected = &a;
    else if (choice == 2) selected = &b;
    if (selected) *selected += delta;
    out << "a=" << a << " b=" << b << " selected=" << (selected ? "YES" : "NO") << '\n';
}

bool adjust(std::int64_t* value, std::int64_t delta) {
    if (!value) return false;
    *value += delta;
    return true;
}
void nullable(std::istream& in, std::ostream& out) {
    auto value = integer(in);
    const auto delta = integer(in);
    const bool present = integer(in, 0, 1) == 1;
    const bool changed = adjust(present ? &value : nullptr, delta);
    out << "changed=" << changed << " value=" << value << '\n';
}

void const_pointers(std::istream& in, std::ostream& out) {
    auto a = integer(in);
    const auto b = integer(in);
    const auto delta = integer(in);
    const std::int64_t* reader = &a;
    std::int64_t* const fixed = &a;
    *fixed += delta;
    out << "first=" << *reader << " fixed=" << *fixed << '\n';
    reader = &b;
    out << "second=" << *reader << " fixed=" << *fixed << '\n';
}

void indexed(std::istream& in, std::ostream& out) {
    auto data = values(in);
    const auto index = integer(in);
    const auto replacement = integer(in);
    if (index < 0 || static_cast<std::size_t>(index) >= data.size()) {
        out << "INVALID\n"; return;
    }
    auto* element = data.data() + index;
    *element = replacement;
    write_values(out, data);
}

void scan(std::istream& in, std::ostream& out) {
    const auto data = values(in);
    if (data.empty()) { out << "EMPTY\n"; return; }
    const auto* best = data.data();
    std::int64_t sum = 0;
    for (const auto* p = data.data(); p != data.data() + data.size(); ++p) {
        sum += *p;
        if (*p > *best) best = p;
    }
    out << "max=" << *best << " sum=" << sum << '\n';
}

void find_position(std::istream& in, std::ostream& out) {
    const auto data = values(in);
    const auto target = integer(in);
    std::ptrdiff_t result = -1;
    if (!data.empty()) {
        const auto* begin = data.data();
        for (auto* p = begin; p != begin + data.size(); ++p) {
            if (*p == target) { result = p - begin; break; }
        }
    }
    out << "index=" << result << '\n';
}
}

const std::vector<Exercise>& pointers() {
    static const std::vector<Exercise> tasks = {
        {"Выбор объекта указателем", select},
        {"Необязательный указатель", nullable},
        {"Указатель на const и const-указатель", const_pointers},
        {"Запись по индексу с нуля", indexed},
        {"Обход массива указателем", scan},
        {"Поиск адреса элемента", find_position},
    };
    return tasks;
}
}
