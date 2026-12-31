/* cf-test
purpose = "Prefer the ternary head when both match a template with defaults."
clauses = ["temp.arg.template", "temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class> class X, class T> int pick(X<T>) { return 1; }
template<template<class, class, class> class X, class T, class U, class V>
int pick(X<T, U, V>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
