/* cf-test
purpose = "Match a template passed to another deduced template against an applied template."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class T> struct Key {};
template<template<template<class> class> class K, template<class> class X,
         template<class> class Y, class T>
int pick(K<X>, Y<T>) {
  return 1;
}
template<template<template<class> class> class K, template<class> class X,
         class T>
int pick(K<X>, X<T>) {
  return 42;
}
int main() { return pick(Key<A>{}, A<int>{}); }
