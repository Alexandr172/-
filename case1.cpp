#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

long long sumNegativeBetweenExtremes(const std::vector<long long>& values) {
    if (values.size() < 2) {
        throw std::invalid_argument("Массив должен содержать не менее двух элементов");
    }

    const auto minIt = std::min_element(values.begin(), values.end());
    const auto maxIt = std::max_element(values.begin(), values.end());
    const std::size_t minIndex = static_cast<std::size_t>(
        std::distance(values.begin(), minIt));
    const std::size_t maxIndex = static_cast<std::size_t>(
        std::distance(values.begin(), maxIt));

    const std::size_t left = std::min(minIndex, maxIndex) + 1;
    const std::size_t right = std::max(minIndex, maxIndex);

    long long sum = 0;
    for (std::size_t index = left; index < right; ++index) {
        if (values[index] < 0) {
            sum += values[index];
        }
    }
    return sum;
}

int main() {
    std::size_t size = 0;
    std::cout << "Введите N: ";
    if (!(std::cin >> size) || size < 2) {
        std::cerr << "Ошибка: N должно быть целым числом не меньше 2.\n";
        return 1;
    }

    std::vector<long long> values(size);
    std::cout << "Введите " << size << " элементов массива: ";
    for (std::size_t index = 0; index < size; ++index) {
        if (!(std::cin >> values[index])) {
            std::cerr << "Ошибка: элемент A[" << index
                      << "] не является целым числом.\n";
            return 1;
        }
    }

    try {
        std::cout << "Сумма отрицательных элементов между минимумом и максимумом: "
                  << sumNegativeBetweenExtremes(values) << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
