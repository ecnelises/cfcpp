/* cf-test
purpose = "Prefer a specific template taking a deduced integer."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<int> struct N {};
template<template<int> class X, int I> int pick(X<I>) { return 1; }
template<int I> int pick(N<I>) { return 42; }
int main() { return pick(N<2>{}); }
