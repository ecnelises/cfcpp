/* cf-test
purpose = "A leading scope operator still permits a template template argument."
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
  using R = A<::NS::X>;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::R::f();
}
