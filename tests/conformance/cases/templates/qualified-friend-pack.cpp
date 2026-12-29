/* cf-test
purpose = "Grant the primary with an unnamed type pack access even for the empty specialization."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual", "temp.variadic"]
mode = "run"
result = 42
*/
template<class> struct Wrap;
namespace A {
template<class...> struct R {
  template<class T> int read(T &t) const { return t.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<class...> friend struct ::A::R;
};
int main() {
  Box<int> x;
  return A::R<>{}.read(x);
}
