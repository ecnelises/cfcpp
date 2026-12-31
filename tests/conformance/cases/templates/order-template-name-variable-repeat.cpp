/* cf-test
purpose = "Choose the variable specialization requiring a common template."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class...> inline constexpr int result = 0;
template<template<class> class X, template<class> class Y, class T, class U>
inline constexpr int result<X<T>, Y<U>> = 1;
template<template<class> class X, class T, class U>
inline constexpr int result<X<T>, X<U>> = 42;
int main() { return result<A<int>, A<long>>; }
