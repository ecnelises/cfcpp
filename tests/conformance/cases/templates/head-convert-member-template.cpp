/* cf-test
purpose = "Resolve the supplied member template in its own class scope."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
struct S {
  template<long N> struct Tag {
    static constexpr int v = int(N);
  };
};
template<template<int> class C> int get() { return C<42>::v; }
int main() { return get<S::Tag>(); }
