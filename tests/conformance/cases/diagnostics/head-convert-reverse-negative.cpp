/* cf-test
purpose = "Diagnose a negative argument in the requested unsigned parameter."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct Given {
  static int get() { return 42; }
};
template<template<unsigned N> class C> int test() { return C<-1>::get(); } // cf-fail
int main() { return test<Given>(); }
