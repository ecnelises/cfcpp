/* cf-test
purpose = "Require the specified cv-qualification on an exact member pointer argument."
clauses = ["dcl.mptr", "temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {};
template<class> struct Key {};
template<template<class> class X, class T> int choose(Key<T X<T>::*const>) {
  return 42;
}
int main() { return choose(Key<int Box<int>::*>{}); } // cf-fail
