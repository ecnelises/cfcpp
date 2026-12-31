/* cf-test
purpose = "Test a protected class template from its owner."
clauses = ["temp.arg.template", "class.access"]
mode = "run"
result = 42
*/
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
protected:
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return C<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
