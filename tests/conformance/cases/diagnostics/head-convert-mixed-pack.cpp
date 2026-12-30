/* cf-test
purpose = "Keep the fixed parameter comparison strict in a one-to-many pack match."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
template<long N, class T> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<int N, class... Ts> class C> int test() {
  return C<40, int>::get();
}
int main() { return test<Given>(); } // cf-fail
