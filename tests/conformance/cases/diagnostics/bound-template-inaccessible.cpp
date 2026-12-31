/* cf-test
purpose = "Check access to a class template named in a concept-id."
clauses = ["temp.arg.template", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
  template<class T> struct Inner {
    T value;
  };
};
int main() { return C<B::Inner> ? 42 : 0; } // cf-fail
