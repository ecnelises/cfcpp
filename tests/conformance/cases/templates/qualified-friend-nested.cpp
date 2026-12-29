/* cf-test
purpose = "End the friend declaration in the nested class scope."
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
namespace C = A::B;
template<class T> class Box {
  int v = 42;
  struct Nested {
    template<class> friend class C::Reader;
  };
};
int main() { return sizeof(Box<int>) ? 42 : 1; }
