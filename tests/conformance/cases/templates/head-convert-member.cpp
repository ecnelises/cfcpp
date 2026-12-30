/* cf-test
purpose = "Bind a nested parameter against the enclosing class argument."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int N> struct X {
  static constexpr int k = N;
};
template<class T> struct S {
  template<template<T> class F> static int get() { return F<42>::k; }
};
int main() { return S<long>::get<X>(); }
