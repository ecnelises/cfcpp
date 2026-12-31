/* cf-test
purpose = "Diagnose overlap between a repeated argument and a longer class head."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class> struct Select {
  static constexpr int n = 0;
};
template<template<class, class> class X, class T> struct Select<X<T, T>> {
  static constexpr int n = 1;
};
template<template<class, class, class> class X, class T, class U, class V>
struct Select<X<T, U, V>> {
  static constexpr int n = 42;
};
int main() { return Select<Box<int>>::n; } // cf-fail
