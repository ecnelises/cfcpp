/* cf-test
purpose = "Prefer an application to a specific integral constant."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<int> struct N {};
template<template<int> class X, int I> int pick(X<I>) { return 1; }
template<template<int> class X> int pick(X<2>) { return 42; }
int main() { return pick(N<2>{}); }
