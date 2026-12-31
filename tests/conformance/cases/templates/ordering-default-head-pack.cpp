/* cf-test
purpose = "Match a fixed head against an abbreviated variadic head."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class...> class X, class T> int test(X<T>) { return 1; }
template<template<class, class, class> class X, class T, class U, class V>
int test(X<T, U, V>) {
  return 42;
}
int main() { return test(Box<int>{}); }
