/* cf-test
purpose = "Apply a constrained fixed head to an unconstrained supplied template."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long N> struct X {
  static constexpr int value = int(N);
};
template<template<int N>
           requires(N > 0)
         class T>
int get() {
  return T<42>::value;
}
int main() { return get<X>(); }
