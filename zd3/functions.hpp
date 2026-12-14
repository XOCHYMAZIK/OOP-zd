#pragma once

#include <cmath>
#include <random>

namespace plain {
// Обычная гипотенуза.
template <typename Result, typename Input>
Result hypotenuse(const Input& a, const Input& b, std::mt19937& generator) {
    const long double x = static_cast<long double>(a);
    const long double y = static_cast<long double>(b);
    return static_cast<Result>(std::hypot(x, y));
}
} // namespace plain

namespace bonus {
// Гипотенуза с вероятностью 50% получить прибавку от 1 до 10.
template <typename Result, typename Input>
Result hypotenuse(const Input& a, const Input& b, std::mt19937& generator) {
    long double result = plain::hypotenuse<long double, Input>(a, b, generator);
    std::bernoulli_distribution add_bonus(0.5);
    std::uniform_int_distribution<int> bonus_value(1, 10);
    if (add_bonus(generator)) {
        result += bonus_value(generator);
    }
    return static_cast<Result>(result);
}
} // namespace bonus
