/* cf-test
purpose = "Accept an auto parameter against a decltype(auto) parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<decltype(auto)> struct Given {
  static constexpr int value = 42;
};
template<template<auto> class P> struct Take {
  static constexpr int value = P<42>::value;
};
int main() { return Take<Given>::value; }
