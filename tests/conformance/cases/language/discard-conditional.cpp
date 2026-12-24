/* cf-test
purpose = "Discarding a conditional or comma expression still evaluates the selected operands."
clauses = ["expr.context", "expr.cond", "expr.comma"]
mode = "run"
result = 42
*/
constexpr int f(int k) {
  int a[3];
  int n = 0;
  (void)(k ? a[n++] : a[++n]);
  (void)(++n, a[n]);
  return n + 40;
}
static_assert(f(1) == 42 && f(0) == 42);
int main() { return f(0); }
