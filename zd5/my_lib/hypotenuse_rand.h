#pragma once
#include "hypotenuse.h"
#include <random>
namespace my_lib::randver {
template<class T> double hypotenuse_rand(T a,T b) {
 static thread_local std::mt19937 engine{std::random_device{}()};
 std::bernoulli_distribution addNoise(0.5);
 std::uniform_int_distribution<int> noise(0,10);
 return usual::hypotenuse(a,b)+(addNoise(engine)?noise(engine):0);
}}
