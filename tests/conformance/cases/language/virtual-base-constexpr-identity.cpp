/* cf-test
purpose = "Implicit constant construction preserves aliasing through the virtual base."
clauses = ["class.mi","dcl.constexpr","expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct V {
  int n = 0;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
constexpr int f() {
  D d;
  L &l = d;
  R &r = d;
  l.n = 42;
  return &l.n == &r.n ? r.n : 0;
}
static_assert(f() == 42);
int main() { return f(); }
