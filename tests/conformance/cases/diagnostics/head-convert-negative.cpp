/* cf-test
purpose = "Diagnose narrowing a negative value in the supplied unsigned parameter."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<unsigned N> struct Given {
  static int get() { return 42; }
};
template<template<int N> class C> int test() { return C<-1>::get(); } // cf-fail
int main() { return test<Given>(); }
