/* cf-test
purpose = "Check a static assertion that inspects the constructed class specialization."
clauses = ["class.default.ctor", "stmt.if", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct D {
  int n = 42;
  D() = default;
};
int main() {
  if constexpr (false) {
    static_assert(D<int>{}.n == 41); // cf-fail
  }
  return 42;
}
