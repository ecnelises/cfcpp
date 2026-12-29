/* cf-test
purpose = "Test the exception specification of an indirect call through a typedef."
clauses = ["except.spec"]
mode = "run"
result = 42
*/
typedef int Q(int n) noexcept;
int f(int n) noexcept { return n; }
int main() {
  Q *p = f;
  static_assert(noexcept(p(42)));
  return p(42);
}
