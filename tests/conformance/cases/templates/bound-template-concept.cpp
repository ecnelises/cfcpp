/* cf-test
purpose = "Instantiate a requirement on a private class template supplied inside its owner."
clauses = ["temp.arg.template", "class.access", "expr.prim.req"]
mode = "run"
result = 42
*/
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return C<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
