/* cf-test
purpose = "Supply a private class through a namespace alias template."
clauses = ["temp.arg.template", "class.access"]
mode = "run"
result = 42
*/
template<template<class> class F> using R = F<int>;
class B {
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return R<Inner>{42}.value; }
};
int main() { return B::go(); }
