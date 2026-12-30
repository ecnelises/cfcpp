/* cf-test
purpose = "Convert a long literal to a fixed int parameter after placeholder deduction."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int N> struct Given {
  static int get() { return N + 2; }
};
template<template<auto N> class C> int test() { return C<40L>::get(); }
int main() { return test<Given>(); }
