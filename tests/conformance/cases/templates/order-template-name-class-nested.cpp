/* cf-test
purpose = "Reuse a template name at two depths when ordering class specializations."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class> class X, template<class> class Y, class T>
struct Choice<X<Y<T>>> {
  static constexpr int value = 1;
};
template<template<class> class X, class T> struct Choice<X<X<T>>> {
  static constexpr int value = 42;
};
int main() { return Choice<A<A<int>>>::value; }
