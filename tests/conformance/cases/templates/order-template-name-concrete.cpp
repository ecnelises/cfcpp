/* cf-test
purpose = "Prefer a specific template over an otherwise identical template parameter."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class X, class T> int pick(X<T>) { return 1; }
template<class T> int pick(A<T>) { return 42; }
int main() { return pick(A<int>{}); }
