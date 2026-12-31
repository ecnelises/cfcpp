/* cf-test
purpose = "Keep incomparable class patterns unordered despite an extra constraint."
clauses = ["temp.spec.partial.order", "temp.constr.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.constr.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class> class X, template<class> class Y, class T>
struct Choice<X<T>, Y<T>> {
  static constexpr int value = 1;
};
template<template<class> class X, class T, class U>
  requires Good<T>
struct Choice<X<T>, X<U>> {
  static constexpr int value = 42;
};
int main() { return Choice<A<int>, A<int>>::value; } // cf-fail
