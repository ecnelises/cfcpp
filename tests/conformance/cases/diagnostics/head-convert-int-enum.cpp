/* cf-test
purpose = "Reject a conversion from the requested int type back to an enumeration."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
enum Choice { A = 40 };
template<Choice N> struct Given {
  static int get() { return 42; }
};
template<template<int N> class C> int test() { return C<A>::get(); }
int main() { return test<Given>(); } // cf-fail
