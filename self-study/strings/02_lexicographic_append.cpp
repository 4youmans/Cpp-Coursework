#include <iostream>
#include <string>

int main() {
    std::string first;
    std::string second;
    std::cin >> first >> second;

    if (first == second) {
        std::cout << "SAME\n";
    } else if (first < second) {
        std::cout << "FIRST\n";
    } else {
        std::cout << "SECOND\n";
    }

    first += 'x';
    std::cout << (first == second ? 1 : 0) << '\n';
}

// Прогноз для задания:
// a a    -> SAME, 0: после добавления x первая строка уже не равна второй.
// ab abx -> FIRST, 1: ab лексикографически короче abx и после добавления x совпадает.
// z aa   -> SECOND, 0: сравниваются символы, поэтому z больше a; zx тоже не равно aa.
