#include <iomanip>
#include <iostream>
#include <string>

int main() {
    std::string code;
    std::string quantity_text;
    std::string price_text;
    std::cin >> code >> quantity_text >> price_text;

    const int quantity = std::stoi(quantity_text);
    const double price = std::stod(price_text);

    std::cout << code << '-' << std::to_string(quantity) << '\n';
    std::cout << std::fixed << std::setprecision(2)
              << quantity * price << '\n';
}
