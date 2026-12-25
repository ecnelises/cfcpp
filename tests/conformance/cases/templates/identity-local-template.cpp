/* cf-test
purpose = "A template template argument from an unnamed namespace keeps its own identity."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-template.cc"]
*/
template<template<class> class Target> int call() { return Target<int>::f(); }
namespace { template<class> struct Local { static int f() { return 12; } }; }
int own() { return call<Local>(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}
