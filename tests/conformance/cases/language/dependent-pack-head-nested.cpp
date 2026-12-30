/* cf-test
purpose = "Instantiate a nested alias through a dependent template head and expand the converted values."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, unsigned... I> struct Q {
  static constexpr int n = (0 + ... + I);
};
template<template<class E, E...> class A> struct F {
  template<class U, U... I> using Apply = A<U, I...>;
};
int main() { return F<Q>::Apply<long, 20, 22>::n; }
