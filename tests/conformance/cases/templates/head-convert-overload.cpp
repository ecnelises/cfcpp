/* cf-test
purpose = "Keep the viable overload after forming a dependent return type."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int V> struct X {
  static constexpr int v = V;
};
template<template<unsigned> class T> auto h(int) -> decltype(T<42>::v) {
  return T<42>::v;
}
template<template<unsigned> class T> int h(...) { return 1; }
int main() { return h<X>(0); }
