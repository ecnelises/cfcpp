/* cf-test
purpose = "A qualified inline namespace template still needs arguments for a static member pointer."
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
  template<class U> static ::A::Reader *p; // cf-fail
};
int main() {
  Box<int> x;
  return A::Reader<Box<int>>{}.get(x);
}
