/* cf-test
purpose = "Match a repeated prefix in the longer variable head."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class> inline constexpr int select = 0;
template<template<class, class> class X, class T, class U>
inline constexpr int select<X<T, U>> = 1;
template<template<class, class, class> class X, class T, class V>
inline constexpr int select<X<T, T, V>> = 42;
int main() { return select<Box<int>>; }
