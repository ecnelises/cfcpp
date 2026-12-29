/* cf-test
purpose = "A template template parameter can default to a member template of a fixed specialization."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U> struct Y {};
  template<template<class> class Z = X<int>::template Y> // cf-fail
  static int f() {
    return sizeof(Z<int>) + 41;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
