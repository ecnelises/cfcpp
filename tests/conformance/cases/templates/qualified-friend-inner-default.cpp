/* cf-test
purpose = "A default in the parameter list of a template template parameter belongs to that list."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "run"
result = 42
*/
template<class, int> struct Tag {};
namespace N {
template<template<class, int> class T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<template<class, int = 2> class> friend struct ::N::R;
};
int main() {
  X<char> x;
  return N::R<Tag>{}.get(x);
}
