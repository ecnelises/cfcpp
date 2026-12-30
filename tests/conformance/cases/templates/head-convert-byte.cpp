/* cf-test
purpose = "Pass the largest unsigned char value through a wider parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<unsigned char N> struct Given {
  static int get() { return int(N) - 213; }
};
template<template<int N> class C> int test() { return C<255>::get(); }
int main() { return test<Given>(); }
