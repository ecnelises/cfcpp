/* cf-test
purpose = "Order specializations under an ordinary pointer."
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
template<class M, class T> struct Select<M T::**> {
  static constexpr int value = 1;
};
template<template<class> class X, class T> struct Select<T X<T>::**> {
  static constexpr int value = 42;
};
int main() { return Select<int Box<int>::**>::value; }
