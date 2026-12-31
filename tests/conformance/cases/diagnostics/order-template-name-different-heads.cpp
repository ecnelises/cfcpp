/* cf-test
purpose = "An extra defaulted template parameter prevents ordering by constraints."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<template<class> class X, class T> int pick(X<T>) { return 1; }
template<template<class> class X, class T, class Z = T>
  requires Good<T>
int pick(X<T>) {
  return 42;
}
int main() { return pick(A<int>{}); } // cf-fail
