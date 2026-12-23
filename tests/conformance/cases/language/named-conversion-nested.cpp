/* cf-test
purpose = "Nested template arguments and namespace qualifiers belong to the conversion target."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct A {
  T x;
};
namespace n {
template <class T> struct Box {
  T n;
};
} // namespace n
struct X {
  operator n::Box<A<int>>() const { return {{42}}; }
};
int main() {
  X x;
  return x.operator n::Box<A<int>>().n.x;
}
