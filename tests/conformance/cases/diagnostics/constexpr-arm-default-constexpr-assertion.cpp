/* cf-test
purpose = "Reject a failed comparison using an explicitly constexpr defaulted constructor."
clauses = ["class.default.ctor", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
*/
struct D {
  int n = 42;
  constexpr D() = default;
};
int main() {
  if constexpr (false) {
    static_assert(D{}.n == 41); // cf-fail
  }
  return 42;
}
