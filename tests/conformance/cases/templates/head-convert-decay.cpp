/* cf-test
purpose = "Use an array parameter in a function template applying a pointer template."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
int obj = 40;
template<int *N> struct Given {
  static int get() { return *N + 2; }
};
template<template<int N[8]> class C> int test() { return C<&obj>::get(); }
int main() { return test<Given>(); }
