/* cf-test
purpose = "Preserve ambiguity between a fixed template and an application to a pointer."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class...> inline constexpr int result = 0;
template<template<class> class X, class T>
inline constexpr int result<X<T *>> = 1;
template<class T> inline constexpr int result<A<T>> = 42;
int main() { return result<A<int *>>; } // cf-fail
