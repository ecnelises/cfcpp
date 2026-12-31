/* cf-test
purpose = "Order class specializations using applications to constant arguments."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<int> struct N {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<int> class X, template<int> class Y, int I, int J>
struct Choice<X<I>, Y<J>> {
  static constexpr int value = 1;
};
template<template<int> class X, int I, int J> struct Choice<X<I>, X<J>> {
  static constexpr int value = 42;
};
int main() { return Choice<N<1>, N<2>>::value; }
