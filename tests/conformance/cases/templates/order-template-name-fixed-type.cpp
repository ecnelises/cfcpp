/* cf-test
purpose = "Prefer a pattern that fixes the only argument of an unknown template."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class X, class T> int pick(X<T>) { return 1; }
template<template<class> class X> int pick(X<int>) { return 42; }
int main() { return pick(A<int>{}); }
