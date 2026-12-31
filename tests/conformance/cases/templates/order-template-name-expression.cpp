/* cf-test
purpose = "Compare applications containing a non-deduced expression after renaming."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T>
concept Good = sizeof(T) > 0;
template<class, int> struct N {};
template<template<class, int> class S, class T, int I>
int pick(S<T, I>, S<T, I + 1>) {
  return 1;
}
template<template<class, int> class S, class T, int I>
  requires Good<T>
int pick(S<T, I>, S<T, I + 1>) {
  return 42;
}
int main() { return pick(N<int, 1>{}, N<int, 2>{}); }
