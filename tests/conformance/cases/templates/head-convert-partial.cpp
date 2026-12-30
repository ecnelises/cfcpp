/* cf-test
purpose = "Bind the supplied template and deduce the exact argument of a partial specialization."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long N> struct G {};
template<class T> struct X {
  static constexpr int k = 1;
};
template<template<auto> class F, auto N> struct X<F<N>> {
  static constexpr int k = N;
};
int main() { return X<G<42>>::k; }
