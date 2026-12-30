/* cf-test
purpose = "Apply a requested auto pack to a fixed integer parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int> struct Given {
  static constexpr int value = 42;
};
template<template<auto...> class P> struct Take {
  static constexpr int value = P<42>::value;
};
int main() { return Take<Given>::value; }
