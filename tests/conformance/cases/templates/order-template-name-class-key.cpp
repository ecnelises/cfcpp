/* cf-test
purpose = "Match a template argument against an application nested in the same specialization."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<class T, class U> struct Pair {};
template<template<class> class T> struct Key {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class> class X, template<class> class Y, class T>
struct Choice<Pair<Key<X>, Y<T>>> {
  static constexpr int value = 1;
};
template<template<class> class X, class T> struct Choice<Pair<Key<X>, X<T>>> {
  static constexpr int value = 42;
};
int main() { return Choice<Pair<Key<A>, A<int>>>::value; }
