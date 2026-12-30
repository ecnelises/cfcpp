/* cf-test
purpose = "Preserve identity when a reference binds an existing constant."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
inline constexpr int n = 42;
struct R {
  const int &n;
};
inline constexpr R r{n};
static_assert(&r.n == &n);
int main() { return r.n; }
