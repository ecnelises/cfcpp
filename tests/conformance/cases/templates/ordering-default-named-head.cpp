/* cf-test
purpose = "Prefer a concrete class template over a unary template parameter."
clauses = ["temp.arg.template", "temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<template<class> class X, class T> int pick(X<T>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
