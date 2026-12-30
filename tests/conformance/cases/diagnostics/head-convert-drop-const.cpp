/* cf-test
purpose = "Do not remove pointee const when matching template heads."
clauses = ["temp.arg.template", "conv.qual"]
mode = "diagnose"
code = "E.overload.none"
*/
int obj = 40;
template<int *N> struct Given {
  static int get() { return 42; }
};
template<template<const int *N> class C> int test() { return C<&obj>::get(); }
int main() { return test<Given>(); } // cf-fail
