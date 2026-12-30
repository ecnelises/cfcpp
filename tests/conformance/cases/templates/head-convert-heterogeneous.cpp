/* cf-test
purpose = "Resolve the first type before passing the constant pack to an auto pack."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class U, auto...> struct Given {
  static constexpr int value = 42;
};
template<template<class T, T...> class P> struct Take {
  static constexpr int value = P<int, 1, 2>::value;
};
int main() { return Take<Given>::value; }
