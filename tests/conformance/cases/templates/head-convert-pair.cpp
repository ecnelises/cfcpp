/* cf-test
purpose = "Convert two fixed parameters independently."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<unsigned A, long B> struct X {
  static constexpr int v = int(A + B);
};
template<template<int, short> class C> int get() { return C<20, 22>::v; }
int main() { return get<X>(); }
