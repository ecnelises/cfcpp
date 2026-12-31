/* cf-test
purpose = "Apply an alias in a requires-expression inside a variable template."
clauses = ["temp.arg.template", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F>
constexpr bool flag = requires(F<int> &a) { a.value; };
class B {
  template<class T> using Inner = Box<T>;

public:
  static int go() { return flag<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
