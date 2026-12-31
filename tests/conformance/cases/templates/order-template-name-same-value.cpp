/* cf-test
purpose = "Prefer an identical constant argument at two positions."
clauses = ["temp.deduct.type", "temp.deduct.partial"]
mode = "run"
result = 42
*/
template<int> struct N {};
template<template<int> class X, int I, int J> int pick(X<I>, X<J>) { return 1; }
template<template<int> class X, int I> int pick(X<I>, X<I>) { return 42; }
int main() { return pick(N<1>{}, N<1>{}); }
