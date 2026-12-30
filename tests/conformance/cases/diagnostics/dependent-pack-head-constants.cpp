/* cf-test
purpose = "A provided constant pack cannot fill a type pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template<class T, int...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, class...> class C> using G = C<int, char>;
using R = G<Z>; // cf-fail
int main() { return R::n; }
