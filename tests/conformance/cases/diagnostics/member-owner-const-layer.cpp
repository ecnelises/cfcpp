/* cf-test
purpose = "Retain intermediate pointer qualifications in nested template-ids."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {};
template<class> struct Tag {};
template<template<class> class X, class T> int get(Tag<T X<T>::**>) {
  return 42;
}
int main() { return get(Tag<int Box<int>::*const *>{}); } // cf-fail
