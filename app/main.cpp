#include "course/course.hpp"

#include <charconv>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    if (argc == 1 || (argc == 2 && std::string_view{argv[1]} == "list")) {
        for (const auto& module : course::catalog()) {
            std::cout << module.id << " — " << module.title << '\n';
            for (std::size_t i = 0; i < module.exercises.size(); ++i)
                std::cout << "  " << i + 1 << ". " << module.exercises[i].title << '\n';
        }
        return 0;
    }
    if (argc != 3) {
        std::cerr << "Usage: cpp_course list | cpp_course <module> <number>\n";
        return 1;
    }
    const std::string_view number{argv[2]};
    int index{};
    const auto [end, error] = std::from_chars(number.data(), number.data() + number.size(), index);
    if (error != std::errc{} || end != number.data() + number.size()) {
        std::cerr << "Exercise number must be an integer.\n";
        return 1;
    }
    return course::execute(argv[1], index, std::cin, std::cout);
}
