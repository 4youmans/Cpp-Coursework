#include <iostream>
#include <string>

std::string makeLabel(const std::string& name) {
    // Возвращаем владеющую строку: string_view на локальный label стал бы висячим.
    return "ID-" + name;
}

int main() {
    std::string name;
    std::getline(std::cin, name);

    const std::string label = makeLabel(name);
    name.append("!");
    std::cout << label << '\n' << name << '\n';
}
