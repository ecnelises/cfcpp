/* cf-test
purpose = "A representable long long value converts through the dependent pack."
clauses = ["temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T, int...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<long, 42LL>;
using R = G<Z>;
int main() { return R::n; }
