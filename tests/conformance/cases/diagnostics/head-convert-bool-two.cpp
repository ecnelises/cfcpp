/* cf-test
purpose = "Reject two as a converted bool template argument."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<bool N> struct Given {
  static int get() { return 42; }
};
template<template<int N> class C> int test() { return C<2>::get(); } // cf-fail
int main() { return test<Given>(); }
