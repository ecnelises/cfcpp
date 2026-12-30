/* cf-test
purpose = "Evaluate an explicitly constexpr defaulted constructor inside a discarded statement."
clauses = ["class.default.ctor", "expr.const"]
mode = "run"
result = 42
*/
struct D {
  int n = 42;
  constexpr D() = default;
};
int main() {
  if constexpr (false) {
    constexpr D d{};
    static_assert(d.n == 42);
  }
  return 42;
}
