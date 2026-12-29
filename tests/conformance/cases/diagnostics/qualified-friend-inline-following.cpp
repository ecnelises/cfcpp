/* cf-test
purpose = "A following alias still needs arguments for the template found through an inline namespace."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace A {
inline namespace B {
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};
} // namespace B
} // namespace A
template<class T> class Box {
  int v = 42;
  template<class U> friend class ::A::Reader;
  using P = ::A::Reader; // cf-fail
};
int main() {
  Box<int> x;
  return A::Reader<Box<int>>{}.get(x);
}
