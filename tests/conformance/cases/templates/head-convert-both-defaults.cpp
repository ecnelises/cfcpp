/* cf-test
purpose = "Apply the default for the template and the default for its value."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<unsigned N> struct Box {
  static constexpr int v = N;
};
template<template<int N = 42> class T = Box> struct A {
  static int get() { return T<>::v; }
};
int main() { return A<>::get(); }
