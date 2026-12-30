/* cf-test
purpose = "Apply the requested unsigned conversion before a supplied auto parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<auto N> struct Given {
  static int get() { return 42; }
};
template<template<unsigned N> class C> int test() { return C<-1>::get(); } // cf-fail
int main() { return test<Given>(); }
