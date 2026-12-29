/* cf-test
purpose = "An ordinary elaborated friend still requires arguments for the class template."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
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
  friend class A::Reader; // cf-fail
};
int main() {
  Box<int> x;
  return A::Reader<Box<int>>{}.get(x);
}
