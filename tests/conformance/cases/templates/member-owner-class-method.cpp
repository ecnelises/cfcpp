/* cf-test
purpose = "Deduce a function type as a member before ranking the explicit function pattern."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
template<class T> struct Box {};
template<class...> struct Select {
  static constexpr int value = 0;
};
template<class M, class T> struct Select<M T::*> {
  static constexpr int value = 1;
};
template<template<class> class X, class T> struct Select<T (X<T>::*)() const> {
  static constexpr int value = 42;
};
int main() { return Select<int (Box<int>::*)() const>::value; }
