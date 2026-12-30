/* cf-test
purpose = "Convert a deduced value to the type specified by the supplied first argument."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class U, U N> struct Given {
  static int get() { return int(N) + 2; }
};
template<template<class T, auto N> class C> int test() {
  return C<int, 40L>::get();
}
int main() { return test<Given>(); }
