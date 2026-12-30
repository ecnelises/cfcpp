/* cf-test
purpose = "Reject an invalid rvalue reference argument through a function pointer."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int f(int &&) { return 42; }
constexpr int g(int (*p)(int &&)) {
  int x = 0;
  return p(static_cast<int &&>(*(&x + 1))); // cf-fail
}
static_assert(g(f) == 42);
int main() { return 0; }
