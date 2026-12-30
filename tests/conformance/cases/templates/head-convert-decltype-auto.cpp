/* cf-test
purpose = "Apply a decltype(auto) constant parameter to a fixed integral parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long N> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<decltype(auto) N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); }
