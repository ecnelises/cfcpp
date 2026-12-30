/* cf-test
purpose = "A fixed parameter at the end of a matched pack uses its default argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int I, int J = 22> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<long, 20>;
using R = G<Z>;
int main() { return R::n; }
