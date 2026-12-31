/* cf-test
purpose = "Forward an accessible private template alias through another alias."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F> using R = F<int>;
class B {
  template<class T> using Inner = Box<T>;

public:
  static int go() { return R<Inner>{42}.value; }
};
int main() { return B::go(); }
