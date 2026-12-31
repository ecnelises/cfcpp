/* cf-test
purpose = "Compare repeated arguments where both template heads have slots."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class, class> class X, class T, class U> int test(X<T, U>) {
  return 1;
}
template<template<class, class, class> class X, class T, class V>
int test(X<T, T, V>) {
  return 42;
}
int main() { return test(Box<int>{}); }
