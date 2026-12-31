/* cf-test
purpose = "Compare constraints only after matching equivalent variable patterns."
clauses = ["temp.spec.partial.order", "temp.constr.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.constr.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<class...> inline constexpr int result = 0;
template<template<class> class X, class T>
  requires Good<T>
inline constexpr int result<X<T>> = 1;
template<template<class> class Y, class U>
  requires(Good<U> && true)
inline constexpr int result<Y<U>> = 42;
int main() { return result<A<int>>; }
