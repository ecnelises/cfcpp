/* cf-test
purpose = "Reject an out-of-range long value for an int pack."
clauses = ["temp.arg.nontype", "temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T, int...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<long, 10000000000LL>; // cf-fail
using R = G<Z>;
int main() { return R::n; }
