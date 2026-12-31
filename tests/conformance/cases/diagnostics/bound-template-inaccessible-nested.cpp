/* cf-test
purpose = "Check access when supplying an alias to an alias template."
clauses = ["temp.arg.template", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F> using R = F<int>;
class B {
  template<class T> using Inner = Box<T>;
};
int main() { return R<B::Inner>{42}.value; } // cf-fail
