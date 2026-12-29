/* cf-test
purpose = "Follow a namespace alias in a friend declaration with an unnamed typename parameter."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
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
  template<typename> friend class C::Reader;
};
int main() {
  Box<int> x;
  return C::Reader<Box<int>>{}.get(x);
}
