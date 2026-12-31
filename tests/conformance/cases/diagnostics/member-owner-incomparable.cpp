/* cf-test
purpose = "Leave a concrete owner and a correlated member type unordered."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int choose(T X<T>::*) { return 1; }
template<class T, class M> int choose(M Box<T>::*) { return 42; }
int main() { return choose(&Box<int>::value); } // cf-fail
