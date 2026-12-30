/* cf-test
purpose = "Constant-initialize a local in a discarded statement using its defaulted constructor."
clauses = ["class.default.ctor", "expr.const"]
mode = "run"
result = 42
*/
struct D {
  int n = 42;
  D() = default;
};
int main() {
  if constexpr (false) {
    constexpr D d{};
    static_assert(d.n == 42);
  }
  return 42;
}
