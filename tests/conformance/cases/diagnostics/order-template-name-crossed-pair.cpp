/* cf-test
purpose = "Repeating a template or an argument inside a pair gives different requirements."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct A {};
template<class T, class U> struct Pair {};
template<template<class> class X, template<class> class Y, class T>
int pick(Pair<X<T>, Y<T>>) {
  return 1;
}
template<template<class> class X, class T, class U> int pick(Pair<X<T>, X<U>>) {
  return 42;
}
int main() { return pick(Pair<A<int>, A<int>>{}); } // cf-fail
