/* cf-test
purpose = "An empty pack needs no conversions to the pointer element type."
clauses = ["temp.arg.nontype", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, int *...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<double>;
using R = G<Z>;
int main() { return R::n; }
