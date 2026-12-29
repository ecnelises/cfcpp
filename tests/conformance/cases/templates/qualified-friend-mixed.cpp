/* cf-test
purpose = "A mixed type and integer head can grant friendship to a qualified primary."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class> struct Wrap;
namespace A {
template<typename, int> struct R {
  template<class T> int read(T &t) const { return t.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<typename, int> friend struct ::A::R;
};
int main() {
  Box<int> x;
  return A::R<int, 4>{}.read(x);
}
