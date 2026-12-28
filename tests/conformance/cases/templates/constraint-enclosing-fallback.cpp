/* cf-test
purpose = "A constrained declaration ranks above an unconstrained declaration even with a dependent concept."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T> static int f(T v) { return 1; }
  template<class T>
  static int f(T v)
    requires P<T>
  {
    return 42;
  }
};
int main() { return X<A, B>::f(0); }
