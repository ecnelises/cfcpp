/* cf-test
purpose = "Match const member pointers behind a volatile pointer."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
template<class T> struct Box {};
template<class...> inline constexpr int select = 0;
template<class M, class T>
inline constexpr int select<M T::*const *volatile> = 1;
template<template<class> class X, class T>
inline constexpr int select<T X<T>::*const *volatile> = 42;
int main() { return select<int Box<int>::*const *volatile>; }
