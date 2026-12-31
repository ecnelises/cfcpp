/* cf-test
purpose = "Reuse a template name with different constant arguments."
clauses = ["temp.deduct.type", "temp.deduct.partial"]
mode = "run"
result = 42
*/
template<int> struct N {};
template<template<int> class X, template<int> class Y, int I, int J>
int pick(X<I>, Y<J>) {
  return 1;
}
template<template<int> class X, int I, int J> int pick(X<I>, X<J>) {
  return 42;
}
int main() { return pick(N<1>{}, N<2>{}); }
