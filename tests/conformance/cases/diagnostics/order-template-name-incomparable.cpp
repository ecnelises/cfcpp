/* cf-test
purpose = "A constraint cannot break a tie between incomparable patterns."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<template<class> class X, template<class> class Y, class T>
int pick(X<T>, Y<T>) {
  return 1;
}
template<template<class> class X, class T, class U>
  requires Good<T>
int pick(X<T>, X<U>) {
  return 42;
}
int main() { return pick(A<int>{}, A<int>{}); } // cf-fail
