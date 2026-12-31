/* cf-test
purpose = "Match the bare template argument of a key against a separate application."
clauses = ["temp.deduct.partial", "temp.arg.template"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class T> struct Key {};
template<template<class> class X, template<class> class Y, class T>
int pick(Key<X>, Y<T>) {
  return 1;
}
template<template<class> class X, class T> int pick(Key<X>, X<T>) { return 42; }
int main() { return pick(Key<A>{}, A<int>{}); }
