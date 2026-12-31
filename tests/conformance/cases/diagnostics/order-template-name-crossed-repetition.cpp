/* cf-test
purpose = "Leave repeated templates and repeated arguments unordered."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<template<class> class X, template<class> class Y, class T>
int pick(X<T>, Y<T>) {
  return 1;
}
template<template<class> class X, class T, class U> int pick(X<T>, X<U>) {
  return 42;
}
int main() { return pick(A<int>{}, A<int>{}); } // cf-fail
