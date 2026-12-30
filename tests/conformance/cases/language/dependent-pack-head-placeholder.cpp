/* cf-test
purpose = "A placeholder pack matches a dependent provided pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, T...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, auto...> class C> using G = C<long, 42>;
using R = G<Z>;
int main() { return R::n; }
