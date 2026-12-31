/* cf-test
purpose = "Reject incomparable variable specializations despite an extra constraint."
clauses = ["temp.spec.partial.order", "temp.constr.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.constr.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<class...> inline constexpr int result = 0;
template<template<class> class X, template<class> class Y, class T>
inline constexpr int result<X<T>, Y<T>> = 1;
template<template<class> class X, class T, class U>
  requires Good<T>
inline constexpr int result<X<T>, X<U>> = 42;
int main() { return result<A<int>, A<int>>; } // cf-fail
