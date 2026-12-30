/* cf-test
purpose = "Adjust the requested function type before comparing the supplied pointer."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
constexpr int inc(int n) { return n + 2; }
template<int (*N)(int)> struct Given {
  static int get() { return N(40); }
};
template<template<int N(int)> class C> int test() { return C<inc>::get(); }
int main() { return test<Given>(); }
