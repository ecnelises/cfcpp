/* cf-test
purpose = "A namespace-qualified class template can be passed to a template template parameter."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  template<template<class> class F> struct A {
    static int f() { return F<int>::value; }
  };
  using R = A<NS::X>;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::R::f();
}
