/* cf-test
purpose = "Convert a short default to the supplied int type."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int N> struct Given {
  static int get() { return N + 2; }
};
template<template<short N = 40> class C> int test() { return C<>::get(); }
int main() { return test<Given>(); }
