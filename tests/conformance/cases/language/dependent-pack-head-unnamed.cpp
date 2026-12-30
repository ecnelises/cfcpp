/* cf-test
purpose = "Unnamed fixed parameters participate in pack matching."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int, int> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 20, 22>;
using R = G<Z>;
int main() { return R::n; }
