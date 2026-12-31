/* cf-test
purpose = "Order an alias application against a deduced template."
clauses = ["temp.spec.partial.order", "temp.alias", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.alias", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class T> using Via = A<T>;
template<class...> inline constexpr int result = 0;
template<template<class> class X, class T>
inline constexpr int result<X<T>> = 1;
template<class T> inline constexpr int result<Via<T>> = 42;
int main() { return result<A<int>>; }
