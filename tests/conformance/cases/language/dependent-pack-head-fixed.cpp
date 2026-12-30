/* cf-test
purpose = "A dependent constant pack accepts an int pack for values representable as short."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, int...> struct Z {
  static constexpr int n = 42;
};
template<template<class U, U...> class C> using G = C<short, 20, 22>;
using R = G<Z>;
int main() { return R::n; }
