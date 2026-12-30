/* cf-test
purpose = "Qualify a deduced pointer for the supplied pointer parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
int obj = 40;
template<const int *N> struct Given {
  static int get() { return *N + 2; }
};
template<template<auto *N> class C> int test() { return C<&obj>::get(); }
int main() { return test<Given>(); }
