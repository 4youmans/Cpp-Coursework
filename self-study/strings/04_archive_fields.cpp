#include <iostream>
#include <string>

int main() {
    std::string record;
    std::getline(std::cin, record);

    const auto first_bar = record.find('|');
    const auto last_bar = record.rfind('|');
    if (first_bar == std::string::npos || last_bar == std::string::npos ||
        first_bar == last_bar) {
        std::cout << "INVALID\n";
        return 0;
    }

    const auto sender = record.substr(0, first_bar);
    const auto message = record.substr(first_bar + 1, last_bar - first_bar - 1);
    const auto code = record.substr(last_bar + 1);

    std::cout << "FROM=" << sender << '\n';
    std::cout << "TEXT=" << message << '\n';
    std::cout << "CODE=" << code << '\n';
}
