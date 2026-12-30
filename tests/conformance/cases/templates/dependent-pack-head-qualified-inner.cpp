/* cf-test
purpose = "A genuinely dependent provided pack can receive converted arguments."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T, T... I> struct Z {
  static constexpr int n = (0 + ... + I);
};
template<template<class U, int...> class C> using G = C<short, 20, 22>;
int main() { return G<Z>::n; }
