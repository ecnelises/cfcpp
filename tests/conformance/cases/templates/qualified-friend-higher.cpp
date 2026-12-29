/* cf-test
purpose = "Recognize an unnamed template template parameter in a class friend."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class> struct Wrap;
namespace A {
template<template<class> class> struct R {
  template<class T> int read(T &t) const { return t.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<template<class> class> friend struct ::A::R;
};
int main() {
  Box<int> x;
  return A::R<Wrap>{}.read(x);
}
