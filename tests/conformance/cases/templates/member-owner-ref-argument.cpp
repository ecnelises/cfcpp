/* cf-test
purpose = "Preserve the member pointer's reference in a template argument."
clauses = ["dcl.mptr", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {};
template<class> struct Key {};
template<template<class> class X, class T> int choose(Key<T X<T>::*&>) {
  return 42;
}
int main() { return choose(Key<int Box<int>::*&>{}); }
