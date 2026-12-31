/* cf-test
purpose = "Compare unary and ternary heads in class partial specializations."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class> class X, class T> struct Choice<X<T>> {
  static constexpr int value = 1;
};
template<template<class, class, class> class X, class T, class U, class V>
struct Choice<X<T, U, V>> {
  static constexpr int value = 42;
};
int main() { return Choice<Box<int>>::value; }
