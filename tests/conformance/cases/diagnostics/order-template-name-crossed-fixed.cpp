/* cf-test
purpose = "Leave a fixed template and a fixed argument unordered."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<class T> int pick(A<T>) { return 1; }
template<template<class> class X> int pick(X<int>) { return 42; }
int main() { return pick(A<int>{}); } // cf-fail
