/* cf-test
purpose = "Complete an additional defaulted type parameter on the supplied template."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<long N, class U = int> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<int N> class C> int test() { return C<40>::get(); }
int main() { return test<Given>(); }
