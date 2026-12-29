/* cf-test
purpose = "Preserve noexcept in the declaration of a function."
clauses = ["except.spec"]
mode = "run"
result = 42
*/
typedef int F(int) noexcept;
F f;
int f(int n) noexcept { return n; }
int main() {
  static_assert(noexcept(f(42)));
  return f(42);
}
