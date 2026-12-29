/* cf-test
purpose = "A friend declaration does not make a template name from a namespace alias a type."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace A {
namespace B {
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};
} // namespace B
} // namespace A
namespace C = A::B;
template<class T> class Box {
  int v = 42;
  template<class U> friend class C::Reader;
  using P = C::Reader; // cf-fail
};
int main() {
  Box<int> x;
  return C::Reader<Box<int>>{}.get(x);
}
