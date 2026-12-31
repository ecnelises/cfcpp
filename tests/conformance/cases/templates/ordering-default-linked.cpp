/* cf-test
purpose = "Respect a pointer relationship among additional head arguments."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class> class X, class T> int test(X<T>) { return 1; }
template<template<class, class, class> class X, class T, class U>
int test(X<T, U, U *>) {
  return 42;
}
int main() { return test(Box<int>{}); }
