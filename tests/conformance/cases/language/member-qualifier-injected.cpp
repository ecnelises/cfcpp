/* cf-test
purpose = "Use a base name found only in the object expression type."
clauses = ["expr.ref", "basic.lookup.qual", "temp.local"]
mode = "run"
result = 42
*/
namespace detail {
template <class T> struct Parent {
  int f() { return 42; }
};
} // namespace detail
struct Child : detail::Parent<long> {
  int f() { return 1; }
};
int main() {
  Child x;
  return x.Parent::f();
}
