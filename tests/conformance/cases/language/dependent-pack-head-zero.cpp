/* cf-test
purpose = "Applying a matched template without pack arguments produces an empty pack."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, int...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<int>;
using R = G<Z>;
int main() { return R::n; }
