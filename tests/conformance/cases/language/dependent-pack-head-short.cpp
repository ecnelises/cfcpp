/* cf-test
purpose = "A short pack accepts representable arguments supplied through a dependent long pack."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T, short...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<long, 1, 2, 3>;
using R = G<Z>;
int main() { return R::n; }
