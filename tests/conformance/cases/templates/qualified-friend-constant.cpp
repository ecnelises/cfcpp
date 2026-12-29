/* cf-test
purpose = "A friend declaration with an unnamed constant template parameter refers to a template."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class> struct Wrap;
namespace A {
template<int> struct R {
  template<class T> int read(T &t) const { return t.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<int> friend struct ::A::R;
};
int main() {
  Box<int> x;
  return A::R<4>{}.read(x);
}
