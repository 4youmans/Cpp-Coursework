#include <iostream>
#include <string>
#include <string_view>

void show(std::string_view text) {
    const auto separator = text.find(':');
    if (separator == std::string_view::npos) {
        std::cout << "MISSING\n";
        return;
    }

    const auto payload = text.substr(separator + 1);
    std::cout << payload.size() << '\n' << payload << '\n';
}

int main() {
    std::string command;
    std::getline(std::cin, command);
    show(command);
}
