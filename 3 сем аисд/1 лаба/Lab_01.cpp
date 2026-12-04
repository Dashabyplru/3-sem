#include <iostream>

void hanoi(int n, char source, char target, char auxiliary) {
    if (n == 1) {
        std::cout << "Переместить диск 1 с " << source << " на " << target << std::endl;
        return;
    }
    hanoi(n - 1, source, auxiliary, target); //Переносит (n-1) дисков с исходного стержня на вспомогательный.
    std::cout << "Переместить диск " << n << " с " << source << " на " << target << std::endl; //Переносит самый большой диск с исходного на целевой стержень.
    hanoi(n - 1, auxiliary, target, source); //Переносит (n-1) дисков с вспомогательного стержня на целевой.
}

int main() {
    setlocale(LC_ALL, "RU");
    int n;

    // Запрос количества дисков у пользователя
    std::cout << "Введите количество дисков (N): ";
    while (true) {
        std::cin >> n;
        if (std::cin.fail() || n <= 0) {
            std::cin.clear();
            std::cout << "Пожалуйста, введите положительное целое число." << std::endl;
            std::cout << "Введите количество дисков (N): ";
        } else {
            break;
        }
    }

    // Запрос исходного стержня
    char source;
    std::cout << "Введите исходный стержень (A, B, C): ";
    while (true) {
        std::cin >> source;
        source = toupper(source);
        if (source == 'A' || source == 'B' || source == 'C') {
            break;
        }
        std::cout << "Пожалуйста, введите A, B или C: ";
    }

    // Запрос целевого стержня
    char target;
    std::cout << "Введите стержень, на котором хотите собрать башню (A, B, C): ";
    while (true) {
        std::cin >> target;
        target = toupper(target);
        if ((target == 'A' || target == 'B' || target == 'C') && target != source) {
            break;
        }
        if (target == source) {
            std::cout << "Целевой стержень не должен совпадать с исходным. Введите другой: ";
        } else {
            std::cout << "Пожалуйста, введите A, B или C: ";
        }
    }

    // Вспомогательный стержень — оставшийся из трёх
    char auxiliary;
    for (char peg : {'A', 'B', 'C'}) {
        if (peg != source && peg != target) {
            auxiliary = peg;
            break;
        }
    }

    std::cout << "\nДействия для перемещения " << n << " дисков со стержня "
              << source << " на стержень " << target << ":" << std::endl;
    hanoi(n, source, target, auxiliary);

    return 0;
}
