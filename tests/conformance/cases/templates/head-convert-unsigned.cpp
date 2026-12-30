/* cf-test
purpose = "Rebind a nonnegative int value to an unsigned parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<unsigned N> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<int N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); }
