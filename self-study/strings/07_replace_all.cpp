#include <iostream>
#include <string>

int main() {
    std::string message;
    std::string needle;
    std::string replacement;
    std::getline(std::cin, message);
    std::getline(std::cin, needle);
    std::getline(std::cin, replacement);

    std::size_t replacements = 0;
    std::size_t position = 0;
    while ((position = message.find(needle, position)) != std::string::npos) {
        message.replace(position, needle.size(), replacement);
        position += replacement.size();
        ++replacements;
    }

    std::cout << replacements << '\n' << message << '\n';
}
