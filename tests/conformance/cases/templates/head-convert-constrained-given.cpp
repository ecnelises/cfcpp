/* cf-test
purpose = "Evaluate the supplied constraint when the specialization is formed."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long N>
  requires(N > 0)
struct X {
  static constexpr int value = int(N);
};
template<template<int> class T> int get() { return T<42>::value; }
int main() { return get<X>(); }
