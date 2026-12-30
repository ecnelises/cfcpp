/* cf-test
purpose = "Convert an unscoped enumerator to the supplied integer parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
enum Choice { A = 40 };
template<int N> struct Given {
  static int get() { return N + 2; }
};
template<template<Choice N> class C> int test() { return C<A>::get(); }
int main() { return test<Given>(); }
