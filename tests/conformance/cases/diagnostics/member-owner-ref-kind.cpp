/* cf-test
purpose = "Distinguish references to a member pointer in a nested template-id."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {};
template<class> struct Tag {};
template<template<class> class X, class T> int get(Tag<T X<T>::*&&>) {
  return 42;
}
int main() { return get(Tag<int Box<int>::*&>{}); } // cf-fail
