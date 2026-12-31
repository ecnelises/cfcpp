/* cf-test
purpose = "Correlate a key and an application nested in the same parameter."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class T, class U> struct Pair {};
template<template<class> class T> struct Key {};
template<template<class> class X, template<class> class Y, class T>
int pick(Pair<Key<X>, Y<T>>) {
  return 1;
}
template<template<class> class X, class T> int pick(Pair<Key<X>, X<T>>) {
  return 42;
}
int main() { return pick(Pair<Key<A>, A<int>>{}); }
