/* cf-test
purpose = "A single fixed constant parameter matches the pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 42>;
using R = G<Z>;
int main() { return R::n; }
