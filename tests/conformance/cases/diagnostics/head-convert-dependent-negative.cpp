/* cf-test
purpose = "Check narrowing into a fixed unsigned parameter after resolving the requested type."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class U, unsigned N> struct Given {
  static int get() { return 42; }
};
template<template<class T, T N> class C> int test() {
  return C<int, -1>::get(); // cf-fail
}
int main() { return test<Given>(); }
