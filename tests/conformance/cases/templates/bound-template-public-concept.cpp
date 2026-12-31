/* cf-test
purpose = "Test a public nested template through a concept."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
public:
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return C<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
