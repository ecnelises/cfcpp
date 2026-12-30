/* cf-test
purpose = "Preserve the positional correspondence of identical dependent value parameters."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class U, U> struct Given {
  static constexpr int value = 42;
};
template<template<class T, T> class P> struct Take {
  static constexpr int value = P<int, 42>::value;
};
int main() { return Take<Given>::value; }
