/* cf-test
purpose = "A provided type pack cannot fill a dependent constant pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template<class T, class...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 1, 2>;
using R = G<Z>; // cf-fail
int main() { return R::n; }
