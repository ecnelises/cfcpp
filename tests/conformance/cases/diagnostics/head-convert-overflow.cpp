/* cf-test
purpose = "Reject 256 in the supplied unsigned char parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<unsigned char N> struct Given {
  static int get() { return 42; }
};
template<template<int N> class C> int test() { return C<256>::get(); } // cf-fail
int main() { return test<Given>(); }
