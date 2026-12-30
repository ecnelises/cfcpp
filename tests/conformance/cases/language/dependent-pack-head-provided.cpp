/* cf-test
purpose = "The provided template can itself depend on a preceding type parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, T...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, int...> class C> using G = C<short, 42>;
using R = G<Z>;
int main() { return R::n; }
