#include "course/course.hpp"
#include "course/input.hpp"

#include <iomanip>
#include <string_view>

namespace course::lessons {
namespace {

std::int64_t scale(std::int64_t x) { return x * 2; }
double scale(double x) { return x * 2.0; }
void scaled(std::istream& in, std::ostream& out) {
    const auto whole = integer(in);
    const auto fraction = real(in);
    out << "integer=" << scale(whole) << " real=" << std::fixed << std::setprecision(2)
        << scale(fraction) << '\n';
}

std::int64_t charge(std::int64_t units, std::int64_t rate) { return units * rate; }
std::int64_t charge(std::int64_t units) { return charge(units, 7); }
void charges(std::istream& in, std::ostream& out) {
    const auto units = integer(in, 0, 100'000);
    const auto rate = integer(in, 0, 100'000);
    out << "default=" << charge(units) << " custom=" << charge(units, rate) << '\n';
}

int counter_a(bool reset) {
    static int value = 0;
    if (reset) value = 0;
    return reset ? value : ++value;
}
int counter_b(bool reset) {
    static int value = 0;
    if (reset) value = 0;
    return reset ? value : ++value;
}
void counters(std::istream& in, std::ostream& out) {
    const auto n = count(in);
    counter_a(true);
    counter_b(true);
    for (std::size_t i = 0; i < n; ++i) {
        const auto channel = token(in);
        if (channel == "A") out << "A:" << counter_a(false) << '\n';
        else if (channel == "B") out << "B:" << counter_b(false) << '\n';
        else out << "UNKNOWN\n";
    }
}

enum class Service : int { economy = 1, standard = 2, express = 3 };
std::string_view service_name(Service service) {
    switch (service) {
        case Service::economy: return "ECONOMY";
        case Service::standard: return "STANDARD";
        case Service::express: return "EXPRESS";
    }
    return "UNKNOWN";
}
void service_code(std::istream& in, std::ostream& out) {
    const auto code = integer(in, 0, 100);
    out << service_name(static_cast<Service>(code)) << '\n';
}

enum class Stage : int { queued = 1, packed = 2, sent = 3, cancelled = 4 };
enum class Action : int { advance = 1, cancel = 2 };
Stage transition(Stage stage, Action action) {
    if (action == Action::cancel && stage != Stage::sent) return Stage::cancelled;
    if (action == Action::advance && stage == Stage::queued) return Stage::packed;
    if (action == Action::advance && stage == Stage::packed) return Stage::sent;
    return stage;
}
std::string_view stage_name(Stage stage) {
    switch (stage) {
        case Stage::queued: return "QUEUED";
        case Stage::packed: return "PACKED";
        case Stage::sent: return "SENT";
        case Stage::cancelled: return "CANCELLED";
    }
    return "UNKNOWN";
}
void state_change(std::istream& in, std::ostream& out) {
    const auto stage = static_cast<Stage>(integer(in, 1, 4));
    const auto action = static_cast<Action>(integer(in, 1, 2));
    out << stage_name(transition(stage, action)) << '\n';
}

using Units = std::int64_t;
using Credits = std::int64_t;
namespace limits {
constexpr Units max_units = 20;
constexpr Credits unit_price = 8;
constexpr Credits handling = 25;
}
void fixed_rules(std::istream& in, std::ostream& out) {
    const auto units = integer(in);
    if (units < 1 || units > limits::max_units) out << "INVALID\n";
    else out << "total=" << units * limits::unit_price + limits::handling << '\n';
}

int route(int left, double right) { return left + static_cast<int>(right) + 10; }
int route(double left, int right) { return static_cast<int>(left) + right + 20; }
void overload_choice(std::istream& in, std::ostream& out) {
    const auto mode = token(in);
    const auto a = static_cast<int>(integer(in, -1000, 1000));
    const auto b = static_cast<int>(integer(in, -1000, 1000));
    if (mode == "left") out << route(a, static_cast<double>(b)) << '\n';
    else if (mode == "right") out << route(static_cast<double>(a), b) << '\n';
    else if (mode == "ambiguous") out << "AMBIGUOUS\n";
    else out << "UNKNOWN\n";
}
}

const std::vector<Exercise>& overloads() {
    static const std::vector<Exercise> tasks = {
        {"Перегрузка для целых и вещественных чисел", scaled},
        {"Перегрузка с базовой ставкой", charges},
        {"Независимые локальные static-счётчики", counters},
        {"enum class и проверка кода", service_code},
        {"Переходы между двумя перечислениями", state_change},
        {"Псевдонимы типов и constexpr", fixed_rules},
        {"Выбор однозначной перегрузки", overload_choice},
    };
    return tasks;
}
}
