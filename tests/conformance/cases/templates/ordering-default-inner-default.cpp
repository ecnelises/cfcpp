/* cf-test
purpose = "Use the head's own default in function partial ordering."
clauses = ["temp.arg.template"]
mode = "run"
result = 1
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class, class = int> class X, class T> int test(X<T>) {
  return 1;
}
template<template<class, class> class X, class T, class U> int test(X<T, U>) {
  return 42;
}
int main() { return test(Box<int>{}); }
