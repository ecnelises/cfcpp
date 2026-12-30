/* cf-test
purpose = "Check the reference result even when the caller discards it."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr const int &pass(const int *p) { return *p; } // cf-fail
constexpr int f() {
  int x = 0;
  pass(&x + 1);
  return 42;
}
static_assert(f() == 42);
int main() { return 0; }
