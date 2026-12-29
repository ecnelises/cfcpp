/* cf-test
purpose = "Preserve template template argument identity across the redeclaration."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct A1 {};
template<class> struct A2 {};
class A {
  static constexpr int ok = 42;
  template<template<class> class> friend struct F;
};
template<template<class> class Y> struct F {
  F<A1> *f(F<A1> *p) { return p; }
};
int main() {
  F<A1> a{};
  return F<A2>{}.f(&a) == &a ? 42 : 1;
}
