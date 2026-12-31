/* cf-test
purpose = "Deduce a shared template inside a single pair of specializations."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class T, class U> struct Pair {};
template<template<class> class X, template<class> class Y, class T, class U>
int pick(Pair<X<T>, Y<U>>) {
  return 1;
}
template<template<class> class X, class T, class U> int pick(Pair<X<T>, X<U>>) {
  return 42;
}
int main() { return pick(Pair<A<int>, A<long>>{}); }
