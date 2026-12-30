/* cf-test
purpose = "Preserve the distinct identities of inline reference members."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &a;
  const int &b;
};
inline constexpr R r{1, 41};
static_assert(&r.a != &r.b);
int main() { return r.a + r.b; }
