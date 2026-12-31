/* cf-test
purpose = "Share template bindings between the result and parameter of a callback."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
A<int> convert(A<long>) { return {}; }
template<template<class> class X, template<class> class Y, class T, class U>
int pick(X<T> (*)(Y<U>)) {
  return 1;
}
template<template<class> class X, class T, class U> int pick(X<T> (*)(X<U>)) {
  return 42;
}
int main() { return pick(&convert); }
