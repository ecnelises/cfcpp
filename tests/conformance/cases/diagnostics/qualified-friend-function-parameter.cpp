/* cf-test
purpose = "A pointer parameter of a friend function template cannot name a bare class template."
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
template<class T> class Box {
  int v = 42;
  template<class U> friend void f(::A::B::Reader *); // cf-fail
};
int main() {
  Box<int> x;
  return A::B::Reader<Box<int>>{}.get(x);
}
