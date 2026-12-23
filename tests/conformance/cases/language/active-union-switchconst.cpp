/* cf-test
purpose = "Permit changing the active variant by assignment during constant evaluation"
clauses = ["class.union","basic.life","expr.const"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
constexpr int f() {
  U u{40};
  u.b = u.a + 2;
  return u.b;
}
static_assert(f() == 42);
int main() { return f(); }
