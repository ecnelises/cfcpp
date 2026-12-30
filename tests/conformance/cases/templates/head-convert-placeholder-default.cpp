/* cf-test
purpose = "Deduce the type of a defaulted auto parameter before conversion."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long N = 11> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<auto N = 40> class C> int test() { return C<>::get(); }
int main() { return test<Given>(); }
