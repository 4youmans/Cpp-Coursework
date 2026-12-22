#include "course/course.hpp"
#include "course/input.hpp"

#include <iomanip>
#include <string>

namespace course::lessons {
namespace {

void fundamental_types(std::istream&, std::ostream& out) {
    const int lockers = 42;
    const short shelf = 12;
    const long long population = 8'000'000'000LL;
    const unsigned int parcels = 30;
    const float ratio = 0.5F;
    const double height = 1.75;
    const char section = 'C';
    const bool open = true;
    out << "int=" << lockers << " bytes=" << sizeof(lockers) << '\n'
        << "short=" << shelf << " bytes=" << sizeof(shelf) << '\n'
        << "long_long=" << population << " bytes=" << sizeof(population) << '\n'
        << "unsigned=" << parcels << " bytes=" << sizeof(parcels) << '\n'
        << "float=" << ratio << " bytes=" << sizeof(ratio) << '\n'
        << "double=" << height << " bytes=" << sizeof(height) << '\n'
        << "char=" << section << " bytes=" << sizeof(section) << '\n'
        << "bool=" << std::boolalpha << open << " bytes=" << sizeof(open) << '\n';
}

void arithmetic(std::istream& in, std::ostream& out) {
    const auto a = integer(in, -10'000, 10'000);
    const auto b = integer(in, -10'000, 10'000);
    auto updated = a;
    updated += b;
    out << "sum=" << updated << " difference=" << a - b << " product=" << a * b << '\n';
    if (b == 0) { out << "division=undefined\n"; return; }
    out << "quotient=" << a / b << " remainder=" << a % b << '\n';
    auto add = a, subtract = a, multiply = a, divide = a, remainder = a;
    add += b; subtract -= b; multiply *= b; divide /= b; remainder %= b;
    out << "compound=" << add << ' ' << subtract << ' ' << multiply
        << ' ' << divide << ' ' << remainder << '\n';
}

void comparisons(std::istream& in, std::ostream& out) {
    const auto x = integer(in);
    const auto y = integer(in);
    out << "less=" << (x < y) << " equal=" << (x == y)
        << " both_positive=" << (x > 0 && y > 0)
        << " either_positive=" << (x > 0 || y > 0) << '\n';
}

void narrowing(std::istream& in, std::ostream& out) {
    const double measured = real(in);
    const auto whole = static_cast<std::int64_t>(measured);
    out << "whole=" << whole << " fraction=" << std::fixed << std::setprecision(2)
        << measured - static_cast<double>(whole) << '\n';
}

void division(std::istream& in, std::ostream& out) {
    const auto a = integer(in);
    const auto b = integer(in);
    if (b == 0) { out << "undefined\n"; return; }
    out << "integer=" << a / b << " real=" << std::fixed << std::setprecision(3)
        << static_cast<double>(a) / static_cast<double>(b) << '\n';
}

void text_conversion(std::istream& in, std::ostream& out) {
    const auto n = integer(in);
    const auto result = n * 3;
    out << "value=" << result << " text=" << std::to_string(result) << '\n';
}
}

const std::vector<Exercise>& basics() {
    static const std::vector<Exercise> tasks = {
        {"Размеры и значения базовых типов", fundamental_types},
        {"Арифметика и составное присваивание", arithmetic},
        {"Сравнения и логические выражения", comparisons},
        {"Отбрасывание дробной части", narrowing},
        {"Целочисленное и вещественное деление", division},
        {"Преобразование строки в число и обратно", text_conversion},
    };
    return tasks;
}
}
