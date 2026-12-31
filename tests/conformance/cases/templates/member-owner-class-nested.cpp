/* cf-test
purpose = "Match a member pointer used as the type of a second member."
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
template<template<class> class X, class T> struct Select<T X<T>::*X<int>::*> {
  static constexpr int value = 42;
};
int main() { return Select<long Box<long>::*Box<int>::*>::value; }
