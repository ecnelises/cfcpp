/* cf-test
purpose = "Pass an accessible public nested template to a function."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<template<class> class F> int use() { return F<int>{42}.value; }
class B {
public:
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return use<Inner>(); }
};
int main() { return B::go(); }
