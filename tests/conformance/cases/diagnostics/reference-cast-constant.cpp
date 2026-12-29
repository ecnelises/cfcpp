/* cf-test
purpose = "Do not treat a reinterpretation as an arithmetic constant expression."
clauses = ["expr.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int f() {
  int x = 42;
  return (unsigned &)x; // cf-fail
}
static_assert(f() == 42);
int main() { return f(); }
