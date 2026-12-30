/* cf-test
purpose = "Check the provided class template constraint with the expanded arguments."
clauses = ["temp.arg.template", "temp.constr"]
mode = "run"
result = 42
*/
template<class T, int... I>
  requires(sizeof...(I) == 2)
struct X {
  static constexpr int n = (0 + ... + I);
};
template<template<class U, U...> class C> using P = C<long, 20, 22>;
int main() { return P<X>::n; }
