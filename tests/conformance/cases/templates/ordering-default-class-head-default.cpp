/* cf-test
purpose = "Preserve the second parameter default of the template template parameter."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "run"
result = 1
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class> struct Select {
  static constexpr int n = 0;
};
template<template<class, class = int> class X, class T> struct Select<X<T>> {
  static constexpr int n = 1;
};
template<template<class, class> class X, class T, class U>
struct Select<X<T, U>> {
  static constexpr int n = 42;
};
int main() { return Select<Box<int>>::n; }
