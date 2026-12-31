/* cf-test
purpose = "Keep a private class template accessible in a wrapper specialization."
clauses = ["temp.arg.template", "class.access"]
mode = "run"
result = 42
*/
template<template<class> class F> struct A {
  F<int> p;
};
class B {
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return A<Inner>{{42}}.p.value; }
};
int main() { return B::go(); }
