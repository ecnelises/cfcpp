/* cf-test
purpose = "A named template parameter can grant friendship through inline namespace lookup."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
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
};
int main() {
  Box<int> x;
  return A::Reader<Box<int>>{}.get(x);
}
