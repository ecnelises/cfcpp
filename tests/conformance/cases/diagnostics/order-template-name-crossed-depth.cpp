/* cf-test
purpose = "Fixing different depths gives incomparable patterns."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<template<class> class X, class T> int pick(X<A<T>>) { return 1; }
template<template<class> class X, class T> int pick(A<X<T>>) { return 42; }
int main() { return pick(A<A<int>>{}); } // cf-fail
