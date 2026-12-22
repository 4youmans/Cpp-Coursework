#pragma once

#include <istream>
#include <ostream>
#include <vector>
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
    const std::vector<Exercise>& exercises;
};

const std::vector<Module>& catalog();
const Module* find_module(std::string_view id);

// 0 — успех, 1 — неизвестная работа, 2 — некорректный ввод.
int execute(std::string_view module, int number, std::istream& in, std::ostream& out);

namespace lessons {
const std::vector<Exercise>& basics();
const std::vector<Exercise>& decisions();
const std::vector<Exercise>& sequences();
const std::vector<Exercise>& containers();
const std::vector<Exercise>& references();
const std::vector<Exercise>& pointers();
const std::vector<Exercise>& ownership();
const std::vector<Exercise>& overloads();
const std::vector<Exercise>& dispatcher();
const std::vector<Exercise>& refactoring();
const std::vector<Exercise>& review();
}
}
