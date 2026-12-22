#include "course/course.hpp"
#include "course/input.hpp"

#include <cmath>
#include <string>
#include <string_view>
#include <utility>

namespace course::lessons {
namespace {

void sign(std::istream& in, std::ostream& out) {
    const auto value = integer(in);
    out << (value < 0 ? "NEGATIVE\n" : value == 0 ? "ZERO\n" : "POSITIVE\n");
}

void larger(std::istream& in, std::ostream& out) {
    const auto a = integer(in);
    const auto b = integer(in);
    const auto ternary = a > b ? a : b;
    std::int64_t branch;
    if (a > b) branch = a;
    else branch = b;
    out << "ternary=" << ternary << " branch=" << branch << '\n';
}

void parity(std::istream& in, std::ostream& out) {
    out << (integer(in) % 2 == 0 ? "EVEN\n" : "ODD\n");
}

void grade(std::istream& in, std::ostream& out) {
    const auto score = integer(in);
    if (score < 0 || score > 100) out << "INVALID\n";
    else if (score >= 90) out << "A\n";
    else if (score >= 80) out << "B\n";
    else if (score >= 70) out << "C\n";
    else if (score >= 60) out << "D\n";
    else out << "F\n";
}

void month(std::istream& in, std::ostream& out) {
    switch (integer(in)) {
        case 1: out << "JAN\n"; break;
        case 2: out << "FEB\n"; break;
        case 3: out << "MAR\n"; break;
        case 4: out << "APR\n"; break;
        case 5: out << "MAY\n"; break;
        case 6: out << "JUN\n"; break;
        case 7: out << "JUL\n"; break;
        case 8: out << "AUG\n"; break;
        case 9: out << "SEP\n"; break;
        case 10: out << "OCT\n"; break;
        case 11: out << "NOV\n"; break;
        case 12: out << "DEC\n"; break;
        default: out << "INVALID\n";
    }
}

void letter(std::istream& in, std::ostream& out) {
    const auto text = token(in);
    if (text.size() != 1) { out << "NOT_LETTER\n"; return; }
    const char c = text.front();
    switch (c) {
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 'A': case 'E': case 'I': case 'O': case 'U':
            out << "VOWEL\n"; break;
        default:
            out << (((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
                    ? "CONSONANT\n" : "NOT_LETTER\n");
    }
}

void leap_year(std::istream& in, std::ostream& out) {
    const auto year = integer(in, 1, 9999);
    const bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    out << (leap ? "LEAP\n" : "COMMON\n");
}

void maximum(std::istream& in, std::ostream& out) {
    const auto a = integer(in);
    const auto b = integer(in);
    const auto c = integer(in);
    std::int64_t nested;
    if (a >= b) {
        if (a >= c) nested = a;
        else nested = c;
    } else {
        if (b >= c) nested = b;
        else nested = c;
    }
    const auto expression = a >= b ? (a >= c ? a : c) : (b >= c ? b : c);
    out << "nested=" << nested << " ternary=" << expression << '\n';
}

void divisible(std::istream& in, std::ostream& out) {
    const auto a = integer(in);
    const auto b = integer(in);
    if (b == 0) out << "UNDEFINED\n";
    else if (a % b == 0) out << "YES\n";
    else out << "NO\n";
}

void approximate(std::istream& in, std::ostream& out) {
    const auto a = real(in);
    const auto b = real(in);
    constexpr double epsilon = 1e-9;
    if (std::abs(a - b) < epsilon) out << "EQUAL\n";
    else out << (a > b ? "A_GREATER\n" : "B_GREATER\n");
}

void day_kind(std::istream& in, std::ostream& out) {
    switch (integer(in)) {
        case 1: case 2: case 3: case 4: case 5: out << "WORKDAY\n"; break;
        case 6: case 7: out << "WEEKEND\n"; break;
        default: out << "INVALID\n";
    }
}

void calculator(std::istream& in, std::ostream& out) {
    const auto op = token(in);
    const auto a = real(in);
    const auto b = real(in);
    double result{};
    switch (op.size() == 1 ? op[0] : '\0') {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (std::abs(b) < 1e-9) { out << "UNDEFINED\n"; return; }
            result = a / b;
            break;
        default: out << "UNDEFINED\n"; return;
    }
    out << result << '\n';
}

void discount(std::istream& in, std::ostream& out) {
    const auto age = integer(in, 0, 120);
    const bool student = integer(in, 0, 1) == 1;
    const bool eligible = age >= 65 || (student && age < 25);
    out << (eligible ? "ELIGIBLE\n" : "REGULAR\n");
}

void sign_and_parity(std::istream& in, std::ostream& out) {
    const auto value = integer(in);
    if (value == 0) { out << "ZERO\n"; return; }
    const auto label = value > 0
        ? (value % 2 == 0 ? "POSITIVE_EVEN\n" : "POSITIVE_ODD\n")
        : (value % 2 == 0 ? "NEGATIVE_EVEN\n" : "NEGATIVE_ODD\n");
    out << label;
}

void signed_comparison(std::istream& in, std::ostream& out) {
    const auto x = static_cast<int>(integer(in));
    const auto y = static_cast<unsigned int>(integer(in, 0, 1'000'000));
    const bool converted = static_cast<unsigned int>(x) < y;
    const bool correct = x < 0 || static_cast<unsigned int>(x) < y;
    out << "converted=" << converted << " correct=" << correct << '\n';
}
}

const std::vector<Exercise>& decisions() {
    static const std::vector<Exercise> tasks = {
        {"Знак числа", sign},
        {"Максимум двумя способами", larger},
        {"Чётность числа", parity},
        {"Оценка по баллам", grade},
        {"Месяц через switch", month},
        {"Гласная, согласная или другой символ", letter},
        {"Високосный год", leap_year},
        {"Максимум из трёх", maximum},
        {"Делимость и нулевой делитель", divisible},
        {"Сравнение с допуском", approximate},
        {"Рабочий или выходной день", day_kind},
        {"Калькулятор через switch", calculator},
        {"Право на скидку", discount},
        {"Знак и чётность через тернарный оператор", sign_and_parity},
        {"Сравнение знакового и беззнакового чисел", signed_comparison},
    };
    return tasks;
}
}
