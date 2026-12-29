/* cf-test
purpose = "A nested parameter list must match the namespace declaration."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class, int> struct Tag {};
namespace N {
template<template<class, int> class T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<template<class> class> friend struct R; // cf-fail
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<Tag>{}.get(x);
}
