/* cf-test
purpose = "Dispatch through a virtual base in constant evaluation."
clauses = ["class.mi","dcl.constexpr","expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct V {
  virtual constexpr int f() const { return 1; }
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  constexpr int f() const override { return 42; }
};
constexpr int test() {
  D d;
  const V &v = d;
  return v.f();
}
static_assert(test() == 42);
int main() { return test(); }
