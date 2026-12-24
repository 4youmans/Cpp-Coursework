#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string owner;
    std::getline(std::cin, owner);
    std::string_view part = owner;

    if (part.size() < 4 || !part.starts_with("[[") || !part.ends_with("]]")) {
        std::cout << "INVALID\n";
        return 0;
    }

    part.remove_prefix(2);
    part.remove_suffix(2);
    std::cout << part.size() << '\n' << part << '\n' << owner << '\n';
}
