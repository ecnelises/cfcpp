/* cf-test
purpose = "An inner default may appear on a matching unqualified friend template."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "run"
result = 42
*/
template<class, int> struct Tag {};
namespace N {
template<template<class, int> class T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<template<class, int = 2> class> friend struct R;
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<Tag>{}.get(x);
}
