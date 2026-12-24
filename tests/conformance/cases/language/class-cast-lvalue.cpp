/* cf-test
purpose = "Direct construction from a class lvalue calls the explicit copy constructor"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : n(40) {}
  explicit constexpr X(const X &x) : n(x.n + 2) {}
};
constexpr int f() {
  X x;
  return static_cast<X>(x).n;
}
static_assert(f() == 42);
int main() { return f(); }
