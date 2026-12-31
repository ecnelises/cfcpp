/* cf-test
purpose = "Keep incomparable variable head patterns ambiguous."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class> inline constexpr int select = 0;
template<template<class, class> class X, class T>
inline constexpr int select<X<T, T>> = 1;
template<template<class, class, class> class X, class T, class U, class V>
inline constexpr int select<X<T, U, V>> = 42;
int main() { return select<Box<int>>; } // cf-fail
