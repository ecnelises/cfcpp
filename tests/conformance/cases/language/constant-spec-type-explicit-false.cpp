/* cf-test
purpose = "Preserve a false explicit conversion in a function type."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr explicit operator bool() const { return false; }
};
using F = int() noexcept(Flag{});
int main() {
  F *p = nullptr;
  return !noexcept(p()) ? 42 : 1;
}
