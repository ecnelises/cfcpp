/* cf-test
purpose = "One produces a non-throwing function type behind a pointer."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
using F = int() noexcept(1);
int main() {
  F *p = nullptr;
  return noexcept(p()) ? 42 : 1;
}
