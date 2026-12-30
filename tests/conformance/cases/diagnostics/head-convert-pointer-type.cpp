/* cf-test
purpose = "Reject a change of pointed-to arithmetic type."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
template<long *N> struct Given {
  static int get() { return 42; }
};
template<template<int *N> class C> int test() { return C<nullptr>::get(); }
int main() { return test<Given>(); } // cf-fail
