/* cf-test
purpose = "Preserve incomparability of a fixed owner and a correlated member type."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
template<class T> struct Box {};
template<class...> struct Select {
  static constexpr int value = 0;
};
template<template<class> class X, class T> struct Select<T X<T>::*> {
  static constexpr int value = 1;
};
template<class T, class M> struct Select<M Box<T>::*> {
  static constexpr int value = 42;
};
int main() { return Select<int Box<int>::*>::value; } // cf-fail
