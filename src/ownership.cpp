#include "course/course.hpp"
#include "course/input.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

namespace course::lessons {
namespace {

void borrowed(std::istream& in, std::ostream& out) {
    auto value = integer(in);
    const bool connected = integer(in, 0, 1) == 1;
    const auto* view = connected ? &value : nullptr;
    if (view) out << "value=" << *view << '\n';
    else out << "EMPTY\n";
}

void rebind(std::istream& in, std::ostream& out) {
    auto a = integer(in);
    auto b = integer(in);
    const auto delta = integer(in);
    auto* selected = &a;
    *selected += delta;
    selected = &b;
    *selected += delta;
    out << a << ' ' << b << '\n';
}

void raw_object(std::istream& in, std::ostream& out) {
    const auto initial = integer(in);
    const auto delta = integer(in);
    auto* owner = new std::int64_t(initial);
    *owner += delta;
    const auto result = *owner;
    delete owner;
    owner = nullptr;
    out << "value=" << result << " released=" << (owner == nullptr) << '\n';
}

void raw_array(std::istream& in, std::ostream& out) {
    const auto input = values(in);
    auto* owner = new std::int64_t[input.size()];
    std::copy(input.begin(), input.end(), owner);
    std::int64_t sum = 0;
    for (std::size_t i = 0; i < input.size(); ++i) sum += owner[i];
    delete[] owner;
    owner = nullptr;
    out << "sum=" << sum << " released=" << (owner == nullptr) << '\n';
}

std::unique_ptr<std::int64_t> make_measurement(std::int64_t value) {
    return value < 0 ? nullptr : std::make_unique<std::int64_t>(value);
}
void factory(std::istream& in, std::ostream& out) {
    const auto owner = make_measurement(integer(in));
    if (owner) out << "value=" << *owner << '\n';
    else out << "EMPTY\n";
}

void transfer(std::istream& in, std::ostream& out) {
    auto source = std::make_unique<std::int64_t>(integer(in));
    auto destination = std::move(source);
    out << "value=" << *destination << " source_empty=" << (!source) << '\n';
}

struct Parcel {
    std::string label;
    std::int64_t grams;
};
void object(std::istream& in, std::ostream& out) {
    auto label = token(in);
    const auto grams = integer(in, 1, 30'000);
    const auto owner = std::make_unique<Parcel>(Parcel{std::move(label), grams});
    out << owner->label << " grams=" << owner->grams << '\n';
}

void snapshot(std::istream& in, std::ostream& out) {
    auto owner = std::make_unique<std::int64_t>(integer(in));
    const auto saved = *owner;
    owner.reset();
    out << "saved=" << saved << " released=" << (!owner) << '\n';
}

void owned_array(std::istream& in, std::ostream& out) {
    const auto input = values(in);
    const auto delta = integer(in);
    auto owner = std::make_unique<std::int64_t[]>(input.size());
    std::int64_t sum = 0;
    for (std::size_t i = 0; i < input.size(); ++i) {
        owner[i] = input[i] + delta;
        sum += owner[i];
    }
    out << "sum=" << sum << '\n';
}
}

const std::vector<Exercise>& ownership() {
    static const std::vector<Exercise> tasks = {
        {"Невладеющий указатель", borrowed},
        {"Переназначение указателя", rebind},
        {"Один объект через new и delete", raw_object},
        {"Массив через new[] и delete[]", raw_array},
        {"Фабрика unique_ptr", factory},
        {"Передача владения перемещением", transfer},
        {"Динамический объект структуры", object},
        {"Сохранение значения перед reset", snapshot},
        {"Динамический массив с RAII", owned_array},
    };
    return tasks;
}
}
