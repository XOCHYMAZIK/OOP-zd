#pragma once
#include <cmath>
namespace my_lib::usual { template<class T> double hypotenuse(T a,T b) { return std::hypot(static_cast<double>(a),static_cast<double>(b)); } }
