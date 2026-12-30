/* cf-test
purpose = "Bind multiple arguments to a supplied constant pack through auto."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long...> struct Given {
  static constexpr int value = 42;
};
template<template<auto...> class P> struct Take {
  static constexpr int value = P<1, 2>::value;
};
int main() { return Take<Given>::value; }
