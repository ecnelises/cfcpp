/* cf-test
purpose = "Ignore top-level const on an inner constant parameter while matching an argument template."
clauses = ["temp.arg.template", "temp.param", "temp.over.link"]
mode = "run"
result = 42
*/
template<template<class T, const T> class F> struct A {
  int read() { return F<int, 42>::value; }
};
template<class U, U N> struct B { static constexpr int value = N; };
int main() { return A<B>{}.read(); }
