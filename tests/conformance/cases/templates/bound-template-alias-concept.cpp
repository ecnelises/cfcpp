/* cf-test
purpose = "Instantiate a requirement on a private alias template."
clauses = ["temp.arg.template", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
  template<class T> using Inner = Box<T>;

public:
  static int go() { return C<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
