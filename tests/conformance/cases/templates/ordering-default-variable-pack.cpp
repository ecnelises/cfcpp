/* cf-test
purpose = "Prefer a concrete abbreviated template-id to a variadic template match."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class...> inline constexpr int result = 0;
template<template<class...> class X, class... T>
inline constexpr int result<X<T...>> = 1;
template<class T> inline constexpr int result<Box<T>> = 42;
int main() { return result<Box<int>>; }
