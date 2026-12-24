/* cf-test
purpose = "Copy an aggregate in a constant expression."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  int n;
};
constexpr int f() {
  C c{0};
  auto copy = auto(c);
  copy.n = 42;
  return copy.n + c.n;
}
static_assert(f() == 42);
int main() { return f(); }
