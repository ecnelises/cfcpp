/* cf-test
purpose = "Reject a value just above the signed char maximum."
clauses = ["temp.arg.nontype", "temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T, signed char...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 128>; // cf-fail
using R = G<Z>;
int main() { return R::n; }
