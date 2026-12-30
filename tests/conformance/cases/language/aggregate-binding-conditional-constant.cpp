/* cf-test
purpose = "Extend only the selected aggregate result and its reference element."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
constexpr const R &r = true ? R{42} : R{0};
static_assert(r.n == 42);
int main() { return r.n; }
