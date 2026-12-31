/* cf-test
purpose = "Reject conflicting deductions from a member type and its declaring class."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {
  T value;
  int constant;
};
template<template<class> class X, class T> int choose(T X<T>::*) { return 42; }
int main() { return choose(&Box<long>::constant); } // cf-fail
