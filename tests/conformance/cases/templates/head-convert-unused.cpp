/* cf-test
purpose = "Do not instantiate an unused member with an invalid dependent application."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<unsigned N> struct Box {
  static constexpr int v = N;
};
template<template<int> class T> struct A {
  static int bad() { return T<-1>::v; }
};
int main() { return 41 + sizeof(A<Box>); }
