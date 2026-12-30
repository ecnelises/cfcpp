/* cf-test
purpose = "Convert a single fixed parameter into the supplied integral pack."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long... N> struct Given {
  static int get() { return int((N + ...)) + 2; }
};
template<template<int N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); }
