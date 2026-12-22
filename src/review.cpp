#include "course/course.hpp"
#include "course/input.hpp"

#include <algorithm>
#include <memory>
#include <numeric>
#include <optional>
#include <string_view>

namespace course::lessons {
namespace {

void invoice(std::istream& in, std::ostream& out) {
    const auto quantity = integer(in, 0, 100'000);
    const auto cents = integer(in, 0, 100'000);
    const auto subtotal = quantity * cents;
    const auto total = quantity >= 10 ? (subtotal * 95 + 50) / 100 : subtotal;
    out << "cents=" << total << '\n';
}

void above(std::istream& in, std::ostream& out) {
    const auto data = values(in);
    const auto limit = integer(in);
    std::int64_t sum = 0;
    std::size_t n = 0;
    for (const auto x : data) if (x > limit) { ++n; sum += x; }
    out << "count=" << n << " sum=" << sum << '\n';
}

void optional_result(std::istream& in, std::ostream& out) {
    auto a = integer(in);
    const auto delta = integer(in);
    const auto b = integer(in);
    const bool save = integer(in, 0, 1) == 1;
    auto adjust = [](std::int64_t& x, std::int64_t d) { x += d; };
    auto distance = [](std::int64_t x, std::int64_t y, std::int64_t* result) {
        if (!result) return false;
        *result = x >= y ? x - y : y - x;
        return true;
    };
    adjust(a, delta);
    std::int64_t result{};
    const bool written = distance(a, b, save ? &result : nullptr);
    out << "a=" << a << " distance=";
    if (written) out << result << '\n';
    else out << "SKIPPED\n";
}

void dynamic_batch(std::istream& in, std::ostream& out) {
    const auto input = values(in);
    const auto offset = integer(in);
    if (input.empty()) { out << "EMPTY\n"; return; }
    auto data = std::make_unique<std::int64_t[]>(input.size());
    std::int64_t positive_sum = 0;
    for (std::size_t i = 0; i < input.size(); ++i) {
        data[i] = input[i] + offset;
        if (data[i] > 0) positive_sum += data[i];
    }
    const auto* low = std::min_element(data.get(), data.get() + input.size());
    out << "min=" << *low << " positive_sum=" << positive_sum << '\n';
}

using Binary = std::int64_t (*)(std::int64_t, std::int64_t);
std::int64_t add(std::int64_t a, std::int64_t b) { return a + b; }
std::int64_t subtract(std::int64_t a, std::int64_t b) { return a - b; }
std::int64_t higher(std::int64_t a, std::int64_t b) { return a > b ? a : b; }
Binary select_binary(std::string_view mode) {
    if (mode == "add") return add;
    if (mode == "sub") return subtract;
    if (mode == "max") return higher;
    return nullptr;
}
void binary_operation(std::istream& in, std::ostream& out) {
    const auto mode = token(in);
    const auto a = integer(in);
    const auto b = integer(in);
    const auto operation = select_binary(mode);
    if (operation) out << operation(a, b) << '\n';
    else out << "INVALID\n";
}

int transform(int x) { return x + 3; }
int transform(int x, int factor) { return x * factor; }
void scope_trace(std::istream& in, std::ostream& out) {
    const auto mode = integer(in, 1, 3);
    int x = 7;
    int result = 0;
    if (mode == 1) result = transform(x);
    else if (mode == 2) {
        int x = 4;
        result = transform(x, 3);
    } else result = transform(x) + transform(2, 5);
    out << "outer=" << x << " result=" << result << '\n';
}

void loop_trace(std::istream& in, std::ostream& out) {
    const auto data = values(in);
    std::int64_t sum = 0;
    std::size_t count_seen = 0;
    for (const auto x : data) {
        if (x == 0) break;
        if (x < 0) continue;
        sum += x;
        ++count_seen;
    }
    out << "count=" << count_seen << " sum=" << sum << '\n';
}

void alias_trace(std::istream& in, std::ostream& out) {
    const auto mode = integer(in, 1, 3);
    int x = 6, y = 9;
    int* p = &x;
    int* q = p;
    int& alias = y;
    if (mode == 1) *q += 3;
    else if (mode == 2) { p = &y; *p -= 2; }
    else { alias += 4; *q = alias; }
    out << "x=" << x << " y=" << y << " p=" << (p == &x ? "x" : "y") << '\n';
}

std::int64_t twice(std::int64_t x) { return 2 * x; }
std::int64_t reverse_sign(std::int64_t x) { return -x; }
void ownership_trace(std::istream& in, std::ostream& out) {
    const auto mode = integer(in, 1, 3);
    const auto input = values(in);
    using Unary = std::int64_t (*)(std::int64_t);
    const Unary functions[] = {twice, reverse_sign, nullptr};
    const auto operation = functions[mode - 1];
    auto data = std::make_unique<std::int64_t[]>(input.size());
    std::int64_t sum = 0;
    for (std::size_t i = 0; i < input.size(); ++i) {
        data[i] = operation ? operation(input[i]) : input[i];
        sum += data[i];
    }
    data.reset();
    out << "sum=" << sum << " released=" << (!data) << '\n';
}

void fixed_extrema(std::istream& in, std::ostream& out) {
    const auto data = values(in);
    if (data.empty()) { out << "EMPTY\n"; return; }
    auto low = data.front(), high = data.front();
    for (const auto x : data) {
        if (x < low) low = x;
        if (x > high) high = x;
    }
    out << "min=" << low << " max=" << high << '\n';
}

void fixed_lifetime(std::istream& in, std::ostream& out) {
    const auto initial = integer(in);
    const auto delta = integer(in);
    const bool enabled = integer(in, 0, 1) == 1;
    std::optional<std::int64_t> result;
    if (enabled) {
        const auto temporary = initial + delta;
        result = temporary;
    }
    if (result) out << *result << '\n';
    else out << "EMPTY\n";
}

void fixed_array(std::istream& in, std::ostream& out) {
    const auto input = values(in);
    const auto offset = integer(in);
    auto data = std::make_unique<std::int64_t[]>(input.size());
    for (std::size_t i = 0; i < input.size(); ++i) data[i] = input[i] + offset;
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (i) out << ' ';
        out << data[i];
    }
    out << '\n';
}

void fixed_dispatch(std::istream& in, std::ostream& out) {
    const auto mode = integer(in);
    const auto data = values(in);
    using Compare = bool (*)(std::int64_t, std::int64_t);
    const auto less = +[](std::int64_t a, std::int64_t b) { return a < b; };
    const auto more = +[](std::int64_t a, std::int64_t b) { return a > b; };
    const Compare rules[] = {less, more};
    if (mode < 1 || mode > 2) { out << "INVALID\n"; return; }
    if (data.empty()) { out << "EMPTY\n"; return; }
    const auto compare = rules[mode - 1];
    auto best = data.front();
    for (const auto x : data) if (compare(x, best)) best = x;
    out << "best=" << best << '\n';
}
}

const std::vector<Exercise>& review() {
    static const std::vector<Exercise> tasks = {
        {"Расчёт счёта со скидкой", invoice},
        {"Сумма значений выше порога", above},
        {"Ссылка и необязательный результат", optional_result},
        {"Пакет измерений в динамической памяти", dynamic_batch},
        {"Выбор бинарной операции", binary_operation},
        {"Трассировка перегрузки и области видимости", scope_trace},
        {"Трассировка break и continue", loop_trace},
        {"Трассировка указателей и ссылки", alias_trace},
        {"Трассировка владения и функции", ownership_trace},
        {"Исправление начальных значений экстремумов", fixed_extrema},
        {"Исправление времени жизни результата", fixed_lifetime},
        {"Исправление выделения массива", fixed_array},
        {"Исправление выбора функции", fixed_dispatch},
    };
    return tasks;
}
}
