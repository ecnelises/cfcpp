/* cf-test
purpose = "Do not extend a temporary bound to the source of an aggregate move."
clauses = ["dcl.init.aggr"]
mode = "run"
result = 42
*/
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
struct Q {
  const D &d;
};
int main() {
  Q q = static_cast<Q &&>(Q{D(42)});
  return live == 0 ? 42 : 1;
}
