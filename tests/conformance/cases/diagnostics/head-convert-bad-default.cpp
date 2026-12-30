/* cf-test
purpose = "Check the supplied unsigned parameter when the requested default is negative."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<unsigned N> struct Given {
  static int get() { return 42; }
};
template<template<int N = -1> class C> int test() { return C<>::get(); } // cf-fail
int main() { return test<Given>(); }
