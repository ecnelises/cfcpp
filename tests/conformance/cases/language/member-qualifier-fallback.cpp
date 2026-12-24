/* cf-test
purpose = "Use the surrounding type alias when class lookup finds no qualifier."
clauses = ["expr.ref", "basic.lookup.qual", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
namespace lib {
template <class T> struct Parent {
  int v;
};
} // namespace lib
struct Child : lib::Parent<int> {};
int main() {
  Child x;
  using B = lib::Parent<int>;
  x.B::v = 42;
  return x.lib::Parent<int>::v;
}
