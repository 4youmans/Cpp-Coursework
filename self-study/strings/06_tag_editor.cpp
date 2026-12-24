#include <iostream>
#include <string>

int main() {
    std::string tag;
    std::size_t position{};
    std::cin >> tag >> position;

    tag.insert(position, "-");
    std::cout << tag << '\n';

    tag.insert(0, "ID:");
    std::cout << tag << '\n';

    tag.append("!");
    std::cout << tag << '\n';

    tag.erase(0, 3);
    std::cout << tag << '\n';
}
