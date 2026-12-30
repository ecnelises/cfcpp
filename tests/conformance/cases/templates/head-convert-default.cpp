/* cf-test
purpose = "Use the requested default instead of a different default on the supplied parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template<long N = 3> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<int N = 40> class C> int test() { return C<>::get(); }
int main() { return test<Given>(); }
