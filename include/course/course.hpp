#pragma once

#include <istream>
#include <ostream>
#include <span>
#include <string_view>

namespace course {

using Handler = void (*)(std::istream&, std::ostream&);

struct Exercise {
    std::string_view title;
    Handler solve;
};

struct Module {
    std::string_view id;
    std::string_view title;
    std::span<const Exercise> exercises;
};

std::span<const Module> catalog();
const Module* find_module(std::string_view id);

// 0 — успех, 1 — неизвестная работа, 2 — некорректный ввод.
int execute(std::string_view module, int number, std::istream& in, std::ostream& out);

namespace lessons {
std::span<const Exercise> basics();
std::span<const Exercise> decisions();
std::span<const Exercise> sequences();
std::span<const Exercise> containers();
std::span<const Exercise> references();
std::span<const Exercise> pointers();
std::span<const Exercise> ownership();
std::span<const Exercise> overloads();
std::span<const Exercise> dispatcher();
std::span<const Exercise> refactoring();
std::span<const Exercise> review();
}
}
