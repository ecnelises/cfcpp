/* cf-test
purpose = "Reject a deduced integer zero as a pointer constant template argument."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
template<int *N> struct Given {
  static int get() { return 42; }
};
template<template<auto N> class C> int test() { return C<0>::get(); } // cf-fail
int main() { return test<Given>(); }
