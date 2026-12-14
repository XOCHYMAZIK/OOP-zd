#include "functions.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using T1 = long;
using T2 = double;

constexpr std::size_t M = 15;
constexpr T1 N = 50000;

T1 unique_random(
    std::mt19937& generator,
    std::uniform_int_distribution<T1>& distribution,
    std::set<T1>& used)
{
    T1 value;

    do {
        value = distribution(generator);
    } while (used.count(value) != 0);

    used.insert(value);
    return value;
}

int main() {
    std::random_device seed;
    std::mt19937 generator(seed());
    std::uniform_int_distribution<T1> distribution(-N, N);
    std::set<T1> used;

    std::array<T1, M> input_array{};
    std::vector<T1> input_vector(M);
    std::list<T1> input_list(M);
    std::deque<T1> input_deque(M);

    for (T1& value : input_array) {
        value = unique_random(generator, distribution, used);
    }

    for (T1& value : input_vector) {
        value = unique_random(generator, distribution, used);
    }

    for (T1& value : input_list) {
        value = unique_random(generator, distribution, used);
    }

    for (T1& value : input_deque) {
        value = unique_random(generator, distribution, used);
    }

    const T1 b = distribution(generator);

    std::vector<T2> result_vector;
    std::list<T2> result_list;
    std::deque<T2> result_deque;
    std::array<T2, M> result_array{};


    for (std::size_t i = 0; i < M; ++i) {
        result_vector.push_back(
            bonus::hypotenuse<T2, T1>(input_array[i], b, generator)
        );
    }

    for (std::vector<T1>::const_iterator it = input_vector.cbegin();
         it != input_vector.cend(); ++it) {
        result_list.push_back(
            bonus::hypotenuse<T2, T1>(*it, b, generator)
        );
    }

    for (const T1& value : input_list) {
        result_deque.push_back(
            bonus::hypotenuse<T2, T1>(value, b, generator)
        );
    }

    for (std::size_t i = 0; i < M; ++i) {
        result_array[i] =
            bonus::hypotenuse<T2, T1>(input_deque[i], b, generator);
    }

    std::list<T1>::const_iterator input_list_it = input_list.cbegin();
    std::list<T2>::const_iterator result_list_it = result_list.cbegin();
    std::vector<std::string> rows;

    for (std::size_t i = 0; i < M; ++i) {
        std::ostringstream row;
        row << std::fixed << std::setprecision(3);

        row << "| " << i + 1
            << " | " << input_array[i]
            << " | " << result_vector[i]
            << " | " << input_vector[i]
            << " | " << *result_list_it
            << " | " << *input_list_it
            << " | " << result_deque[i]
            << " | " << input_deque[i]
            << " | " << result_array[i]
            << " |";

        rows.push_back(row.str());
        ++input_list_it;
        ++result_list_it;
    }

    std::ofstream file("table.md");
    if (!file) {
        std::cerr << "Не удалось открыть table.md для записи.\n";
        return 1;
    }

    file << "# Задание 3.IV — контейнеры\n\n"
         << "T1 = long, T2 = double, M = " << M << ", N = " << N << ".\n\n"
         << "Общий второй аргумент b = " << b << ".\n\n"
         << "Функция: sqrt(a*a + b*b), с вероятностью 50% — прибавка от 1 до 10.\n\n"
         << "Результаты округлены до трёх знаков только при выводе.\n\n"
         << "| № | array: a | vector: результат | vector: a | list: результат "
            "| list: a | deque: результат | deque: a | array: результат |\n"
         << "| --- | --- | --- | --- | --- | --- | --- | --- | --- |\n";

    std::copy(
        rows.cbegin(),
        rows.cend(),
        std::ostream_iterator<std::string>(file, "\n")
    );

    file.close();
    if (!file) {
        std::cerr << "Ошибка записи table.md.\n";
        return 1;
    }

    std::cout << "Создана таблица table.md: " << rows.size() << " строк.\n"
              << "Общий второй аргумент b = " << b << '\n';

    double* mas = new double[5]{1, 2, 3, 4, 5};
    double* p = mas;

    for (int i = 0; i < 5; i++)
    {
        std::cout << *p << std::endl;
        std::cout << p << std::endl;
        ++p;
    }

    std::vector<int> numb = {1, 2, 3, 4, 5};
    int* uk = numb.data();
    std::cout << *uk << std::endl;
    std::cout << *(uk + 1) << std::endl;

    // пройти константный контейнер конст итератором и обычным 

    std::vector<int> v = {1, 2, 3, 4, 5};

    for (std::vector<int>::const_iterator it = v.cbegin(); it != v.cend(); ++it) {
        std::cout << *it << std::endl;
    }

    for (std::vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << std::endl;
    }
}


// фор ичи лямбы файнд аккумулейты