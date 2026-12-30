/* cf-test
purpose = "A placeholder parameter pack accepts heterogeneous integers for an int pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<class T, int...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, auto...> class C> using G = C<int, 20, 22L>;
using R = G<Z>;
int main() { return R::n; }
