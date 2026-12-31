/* cf-test
purpose = "Reject an inaccessible alias as a concept argument."
clauses = ["temp.arg.template", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F>
concept C = requires(F<int> &a) { a.value; };
class B {
  template<class T> using Inner = Box<T>;
};
int main() { return C<B::Inner> ? 42 : 0; } // cf-fail
