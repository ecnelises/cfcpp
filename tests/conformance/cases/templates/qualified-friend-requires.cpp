/* cf-test
purpose = "A matching leading requires-clause belongs to the friend template head."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual", "temp.constr.decl"]
mode = "run"
result = 42
*/
namespace A {
template<class T>
  requires(sizeof(T) > 0)
struct R {
  int get(T &t) const { return t.v; }
};
} // namespace A
template<class T> class Box {
  int v = 42;
  template<class U>
    requires(sizeof(U) > 0)
  friend struct ::A::R;
};
int main() {
  Box<int> x;
  return A::R<Box<int>>{}.get(x);
}
