/* cf-test
purpose = "An integer value cannot initialize the provided pointer parameter."
clauses = ["temp.arg.nontype", "temp.arg.template"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
template<class T, int *...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int, 42>; // cf-fail
using R = G<Z>;
int main() { return R::n; }
