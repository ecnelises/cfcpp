/* cf-test
purpose = "Leave crossed class specializations incomparable even with different pointer depths."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class> class X, class T> struct Choice<X<T *>> {
  static constexpr int value = 1;
};
template<class T> struct Choice<A<T>> {
  static constexpr int value = 42;
};
int main() { return Choice<A<int *>>::value; } // cf-fail
