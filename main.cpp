#include <cmath>
#include <cstdlib>
#include <iostream>
int main() {
    const int CAPACITY = 100;
    int n, mode;
    std::cout << "Введіть n (1..100), режим (0 - випадковий, 1 - ручний): ";
    if (!(std::cin >> n >> mode) || n < 1 || n > CAPACITY ||
        (mode != 0 && mode != 1)) {
        std::cerr << "Некоректні параметри\n"; return 1;
    }
    double realArray[CAPACITY];
    int intArray[CAPACITY];
    if (mode == 0) {
        unsigned seed;
        std::cout << "Введіть seed генератора: ";
        if (!(std::cin >> seed)) return 1;
        std::srand(seed);
        for (int i = 0; i < n; ++i) {
            *(realArray+i) = (std::rand()%201-100)/10.0;
            *(intArray+i) = std::rand()%21-10;
        }
    } else {
        std::cout << "Введіть дійсний масив, потім цілий масив: ";
        for (double* p = realArray; p < realArray+n; ++p)
            if (!(std::cin >> *p) || !std::isfinite(*p) || std::abs(*p)>10) {
                std::cerr << "Елемент поза [-10;10]\n"; return 1;
            }
        for (int* p = intArray; p < intArray+n; ++p)
            if (!(std::cin >> *p) || *p < -10 || *p > 10) {
                std::cerr << "Елемент поза [-10;10]\n"; return 1;
            }
    }
    std::cout << "Дійсний масив: ";
    long double product = 1;
    int negatives = 0;
    for (const double* p = realArray; p < realArray+n; ++p) {
        std::cout << *p << ' ';
        if (*p < 0) { product *= *p; ++negatives; }
    }
    if (negatives) std::cout << "\nДобуток від'ємних = " << product;
    else std::cout << "\nВід'ємних елементів немає";
    int minValue = *intArray, maxValue = *intArray;
    std::cout << "\nЦілий масив: ";
    for (const int* p = intArray; p < intArray+n; ++p) {
        std::cout << *p << ' ';
        if (*p < minValue) minValue = *p;
        if (*p > maxValue) maxValue = *p;
    }
    std::cout << "\nmin = " << minValue << ", max = " << maxValue
              << ", добуток = " << minValue*maxValue << '\n';
}
