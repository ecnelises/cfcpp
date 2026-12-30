/* cf-test
purpose = "Reject a null pointer constant of type nullptr_t in an integer parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<int N> struct Given {
  static int get() { return 42; }
};
template<template<auto N> class C> int test() { return C<nullptr>::get(); } // cf-fail
int main() { return test<Given>(); }
