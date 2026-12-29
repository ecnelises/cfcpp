/* cf-test
purpose = "Resolve a template friend through a namespace alias before granting access."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual", "namespace.alias"]
mode = "run"
result = 42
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
};
int main() {
  Box<int> x;
  return C::Reader<Box<int>>{}.get(x);
}
