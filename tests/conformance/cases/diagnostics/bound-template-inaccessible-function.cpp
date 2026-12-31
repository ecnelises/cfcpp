/* cf-test
purpose = "Reject an inaccessible template in an explicit argument list."
clauses = ["temp.arg.template", "class.access"]
mode = "diagnose"
code = "E.overload.none"
*/
template<template<class> class F> int use() { return F<int>{42}.value; }
class B {
  template<class T> struct Inner {
    T value;
  };
};
int main() { return use<B::Inner>(); } // cf-fail
