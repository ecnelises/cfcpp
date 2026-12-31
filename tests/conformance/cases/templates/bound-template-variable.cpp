/* cf-test
purpose = "Carry a private template into a variable template initializer."
clauses = ["temp.arg.template", "class.access"]
mode = "run"
result = 42
*/
template<template<class> class F>
constexpr bool flag = requires(F<int> &a) { a.value; };
class B {
  template<class T> struct Inner {
    T value;
  };

public:
  static int go() { return flag<Inner> ? 42 : 0; }
};
int main() { return B::go(); }
