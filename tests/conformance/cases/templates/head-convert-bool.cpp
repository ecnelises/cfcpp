/* cf-test
purpose = "Pass the integer one to a bool parameter."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<bool N> struct Given {
  static int get() { return int(N) + 41; }
};
template<template<int N> class C> int test() { return C<1>::get(); }
int main() { return test<Given>(); }
