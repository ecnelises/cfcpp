/* cf-test
purpose = "Recognize the typename spelling in a nested namespace friend declaration."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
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
template<class T> class Box {
  int v = 42;
  template<typename> friend class ::A::B::Reader;
};
int main() {
  Box<int> x;
  return A::B::Reader<Box<int>>{}.get(x);
}
