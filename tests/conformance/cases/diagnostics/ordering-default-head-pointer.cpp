/* cf-test
purpose = "Retain a pointer restriction in the common argument."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class> class X, class T> int test(X<T *>) { return 1; }
template<template<class, class> class X, class T, class U> int test(X<T, U>) {
  return 42;
}
int main() { return test(Box<int *>{}); } // cf-fail
