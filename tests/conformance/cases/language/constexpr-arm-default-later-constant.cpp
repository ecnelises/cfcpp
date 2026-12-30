/* cf-test
purpose = "Keep a defaulted constructor available for later constant evaluation."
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
    D tmp;
  }
  static_assert(D{}.n == 42);
  return 42;
}
