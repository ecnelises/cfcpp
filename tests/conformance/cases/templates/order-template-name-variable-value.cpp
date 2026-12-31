/* cf-test
purpose = "Prefer identical integral arguments applied to a repeated template."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<int> struct N {};
template<class...> inline constexpr int result = 0;
template<template<int> class X, int I, int J>
inline constexpr int result<X<I>, X<J>> = 1;
template<template<int> class X, int I>
inline constexpr int result<X<I>, X<I>> = 42;
int main() { return result<N<1>, N<1>>; }
