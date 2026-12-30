/* cf-test
purpose = "Two named fixed constant parameters match a dependent pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int A, int B> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 20, 22>;
using R = G<Z>;
int main() { return R::n; }
