/* cf-test
purpose = "An extra pointer does not rank an arbitrary template ahead of a concrete template."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<template<class> class X, class T> int pick(X<T *>) { return 1; }
template<class T> int pick(A<T>) { return 42; }
int main() { return pick(A<int *>{}); } // cf-fail
