/* cf-test
purpose = "Pass a protected class to a function template."
clauses = ["temp.arg.template", "class.access"]
mode = "run"
result = 42
*/
template<template<class> class F> int use() { return F<int>{42}.value; }
class B {
protected:
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return use<Inner>(); }
};
int main() { return B::go(); }
