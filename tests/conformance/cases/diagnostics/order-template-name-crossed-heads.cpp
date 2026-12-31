/* cf-test
purpose = "Keep a specific template with independent arguments unordered against two identical applications."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<template<class> class X, class T> int pick(X<T>, X<T>) { return 1; }
template<class T, class U> int pick(A<T>, A<U>) { return 42; }
int main() { return pick(A<int>{}, A<int>{}); } // cf-fail
