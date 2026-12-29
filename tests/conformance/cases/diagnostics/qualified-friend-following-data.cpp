/* cf-test
purpose = "Do not extend the friend declaration to a later elaborated pointer member."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace A {
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<class U> friend class A::Reader;
  class A::Reader *p; // cf-fail
};
int main() {
  Box<int> x;
  return A::Reader<Box<int>>{}.get(x);
}
