/* cf-test
purpose = "Form the requested type from an earlier argument before passing a value to int."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class U, int N> struct Given {
  static int get() { return N + 2; }
};
template<template<class T, T N> class C> int test() {
  return C<long, 40L>::get();
}
int main() { return test<Given>(); }
