#include <iostream>
#include <limits>
#include <string>

int main() {
    int number{};
    std::cin >> number;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string name;
    std::getline(std::cin, name);

    if (name.empty()) {
        std::cout << "EMPTY\n";
        return 0;
    }

    std::cout << number << ':' << name << '\n';
    std::cout << name.size() << '\n';
    std::cout << name.front() << '|' << name.back() << '\n';
}
