/* cf-test
purpose = "The integer value two narrows to bool in the provided pack."
clauses = ["temp.arg.nontype", "temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T, bool...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 2>; // cf-fail
using R = G<Z>;
int main() { return R::n; }
