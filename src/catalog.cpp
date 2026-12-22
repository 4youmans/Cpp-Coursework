#include "course/course.hpp"
#include "course/input.hpp"
#include <sstream>

namespace course {

const std::vector<Module>& catalog() {
    static const std::vector<Module> modules = {
        {"basics", "Типы, ввод и преобразования", lessons::basics()},
        {"decisions", "Условные конструкции", lessons::decisions()},
        {"sequences", "Массивы, векторы и итераторы", lessons::sequences()},
        {"containers", "Контейнеры STL", lessons::containers()},
        {"references", "Ссылки", lessons::references()},
        {"pointers", "Указатели и const", lessons::pointers()},
        {"ownership", "Динамические объекты", lessons::ownership()},
        {"overloads", "Перегрузки и перечисления", lessons::overloads()},
        {"dispatcher", "Указатели на функции и предикаты", lessons::dispatcher()},
        {"refactoring", "Рефакторинг процедурного кода", lessons::refactoring()},
        {"review", "Итоговое повторение", lessons::review()},
    };
    return modules;
}

const Module* find_module(std::string_view id) {
    for (const auto& module : catalog())
        if (module.id == id) return &module;
    return nullptr;
}

int execute(std::string_view id, int number, std::istream& in, std::ostream& out) {
    const auto* module = find_module(id);
    if (!module || number < 1 || static_cast<std::size_t>(number) > module->exercises.size()) {
        out << "UNKNOWN\n";
        return 1;
    }
    try {
        std::ostringstream result;
        module->exercises[static_cast<std::size_t>(number - 1)].solve(in, result);
        out << result.str();
        return 0;
    } catch (const InputError&) {
        out << "ERROR\n";
        return 2;
    }
}
}
