/* cf-test
purpose = "Preserve the cv-qualified element of a private alias during substitution."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
  template<class T> using Inner = Box<T const>;

public:
  static int go() { return C<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
