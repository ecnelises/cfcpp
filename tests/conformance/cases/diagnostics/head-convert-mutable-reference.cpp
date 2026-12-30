/* cf-test
purpose = "Reject reading a mutable object to form a value argument."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.constexpr"
*/
int obj = 40;
template<int N> struct Given {
  static int get() { return N + 2; }
};
template<template<auto &N> class C> int test() { return C<obj>::get(); } // cf-fail
int main() { return test<Given>(); }
