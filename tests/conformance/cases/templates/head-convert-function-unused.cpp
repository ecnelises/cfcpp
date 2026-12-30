/* cf-test
purpose = "Match an unnamed function parameter without instantiating the supplied template."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<int (*)(int)> struct Given {
  static constexpr int value = 42;
};
template<template<int(int)> class P> struct Take {
  static constexpr int value = 42;
};
int main() { return Take<Given>::value; }
