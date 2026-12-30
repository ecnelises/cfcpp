/* cf-test
purpose = "A dependent pointer pack admits a null pointer constant."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T, int *...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int *, nullptr>;
using R = G<Z>;
int main() { return R::n; }
