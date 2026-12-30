/* cf-test
purpose = "Apply an int parameter to a template taking a long."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<long N> struct Given {
  static int get() { return N + 2; }
};
template<template<int N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); }
