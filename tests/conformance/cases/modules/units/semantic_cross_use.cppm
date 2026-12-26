export module semantic_cross_use;

import semantic_cross_base;

export template <class T> struct CrossCalc {
  T val{};
  constexpr T compute() const {
    if constexpr (Wide<T>) {
      return add_bias(twice(val));
    } else {
      return static_cast<T>(val + kBias);
    }
  }
};

export template <class T>
constexpr int cross_eval(T x)
  requires Wide<T>
{
  return add_bias(twice(x)) + kBias;
}
