/* cf-test
purpose = "Pass a qualified pointer to a supplied auto pointer parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
int obj = 40;
template<auto *N> struct Given {
  static int get() { return *N + 2; }
};
template<template<const int *N> class C> int test() { return C<&obj>::get(); }
int main() { return test<Given>(); }
