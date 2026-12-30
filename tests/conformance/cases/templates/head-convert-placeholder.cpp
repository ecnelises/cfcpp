/* cf-test
purpose = "Accept an int parameter through a requested auto parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int N> struct Given {
  static int get() { return N + 2; }
};
template<template<auto N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); }
