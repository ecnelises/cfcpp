/* cf-test
purpose = "Reject an inaccessible argument before forming the variable template."
clauses = ["temp.arg.template", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<template<class> class F>
constexpr bool flag = requires(F<int> &a) { a.value; };
class B {
  template<class T> struct Inner {
    T value;
  };
};
int main() { return flag<B::Inner> ? 42 : 0; } // cf-fail
