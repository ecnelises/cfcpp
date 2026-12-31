/* cf-test
purpose = "Construct the specialization selected by a private alias."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F> int use() { return F<int>{42}.value; }
class B {
  template<class T> using Inner = Box<T const>;

public:
  static int go() { return use<Inner>(); }
};
int main() { return B::go(); }
