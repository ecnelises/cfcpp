/* cf-test
purpose = "Retain the object identity through a deduced lvalue reference parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
int obj = 40;
template<int &N> struct Given {
  static int get() { return N + 2; }
};
template<template<auto &N> class C> int test() { return C<obj>::get(); }
int main() { return test<Given>(); }
