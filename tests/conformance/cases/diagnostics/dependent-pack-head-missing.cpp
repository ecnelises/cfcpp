/* cf-test
purpose = "A matched fixed head still requires every argument without a default."
clauses = ["temp.arg.template", "temp.arg"]
mode = "diagnose"
code = "E.template"
*/
template<class T, int, int> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 20>; // cf-fail
using R = G<Z>;
int main() { return R::n; }
