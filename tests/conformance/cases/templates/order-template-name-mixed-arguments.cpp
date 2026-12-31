/* cf-test
purpose = "Match type and constant parameters of the same template."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class, int> struct N {};
template<template<class, int> class S, template<class, int> class R, class T,
         int I>
int pick(S<T, I>, R<T, I>) {
  return 1;
}
template<template<class, int> class S, class T, int I>
int pick(S<T, I>, S<T, I>) {
  return 42;
}
int main() { return pick(N<int, 1>{}, N<int, 1>{}); }
