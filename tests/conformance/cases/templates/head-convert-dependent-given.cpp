/* cf-test
purpose = "Bind the supplied type from the first argument before checking a fixed long."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class U, U N> struct Given {
  static int get() { return N + 2; }
};
template<template<class T, long N> class C> int test() {
  return C<int, 40L>::get();
}
int main() { return test<Given>(); }
