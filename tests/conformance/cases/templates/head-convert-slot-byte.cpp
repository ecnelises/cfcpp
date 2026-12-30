/* cf-test
purpose = "Keep a value at the upper limit of the requested unsigned char parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int N> struct Given {
  static int get() { return N - 213; }
};
template<template<unsigned char N> class C> int test() { return C<255>::get(); }
int main() { return test<Given>(); }
