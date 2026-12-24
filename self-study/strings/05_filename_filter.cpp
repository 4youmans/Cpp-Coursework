#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string file;
    std::getline(std::cin, file);

    constexpr std::string_view prefix = "report_";
    constexpr std::string_view suffix = ".txt";
    if (file.size() <= prefix.size() + suffix.size() ||
        !file.starts_with(prefix) || !file.ends_with(suffix)) {
        std::cout << "REJECT\n";
        return 0;
    }

    const auto name = file.substr(prefix.size(),
                                  file.size() - prefix.size() - suffix.size());
    std::cout << "ACCEPT\n" << name << '\n';
}
