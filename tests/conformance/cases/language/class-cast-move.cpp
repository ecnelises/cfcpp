/* cf-test
purpose = "An explicit cast of a class xvalue calls the move constructor once"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : n(40) {}
  constexpr X(X &&x) : n(x.n + 1) { x.n = 1; }
};
constexpr int f() {
  X x;
  auto y = static_cast<X>(static_cast<X &&>(x));
  return x.n + y.n;
}
static_assert(f() == 42);
int main() { return f(); }
