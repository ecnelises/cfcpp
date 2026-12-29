/* cf-test
purpose = "Check the arity of a template template parameter in a qualified template friend."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class, int> struct Tag {};
namespace N {
template<template<class, int> class T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<template<class> class> friend struct ::N::R; // cf-fail
};
int main() {
  X<char> x;
  return N::R<Tag>{}.get(x);
}
