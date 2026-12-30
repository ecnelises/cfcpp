/* cf-test
purpose = "Do not match a requested int pack to a fixed long parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
template<long N> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<int... N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); } // cf-fail
