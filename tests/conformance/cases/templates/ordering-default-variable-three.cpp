/* cf-test
purpose = "Compare unary and ternary heads in variable partial specializations."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class...> inline constexpr int result = 0;
template<template<class> class X, class T>
inline constexpr int result<X<T>> = 1;
template<template<class, class, class> class X, class T, class U, class V>
inline constexpr int result<X<T, U, V>> = 42;
int main() { return result<Box<int>>; }
