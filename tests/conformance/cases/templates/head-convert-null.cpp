/* cf-test
purpose = "Convert nullptr to a fixed pointer parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int *N> struct Given {
  static int get() { return N ? 1 : 42; }
};
template<template<auto N> class C> int test() { return C<nullptr>::get(); }
int main() { return test<Given>(); }
