/* cf-test
purpose = "Add const to the pointed-to object when applying the supplied template."
clauses = ["temp.arg.template", "conv.qual"]
mode = "run"
result = 42
*/
int obj = 40;
template<const int *N> struct Given {
  static int get() { return *N + 2; }
};
template<template<int *N> class C> int test() { return C<&obj>::get(); }
int main() { return test<Given>(); }
