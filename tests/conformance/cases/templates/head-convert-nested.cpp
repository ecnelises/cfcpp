/* cf-test
purpose = "Apply the type template rewrite in a nested template parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<unsigned N> struct Base {
  static constexpr int k = N;
};
template<template<int> class F> struct W {
  static int value() { return F<42>::k; }
};
template<template<template<short> class> class C> int get() {
  return C<Base>::value();
}
int main() { return get<W>(); }
