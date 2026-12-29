/* cf-test
purpose = "An unnamed type parameter still introduces a template friend declaration."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace A {
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<class> friend struct A::Reader;
};
int main() {
  Box<int> x;
  return A::Reader<Box<int>>{}.get(x);
}
