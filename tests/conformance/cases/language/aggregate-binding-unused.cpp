/* cf-test
purpose = "Avoid evaluating a nonconstant reference initializer in an unselected branch."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
int get() { return 1; }
struct R {
  const int &n;
};
constexpr R r = false ? R{get()} : R{42};
static_assert(r.n == 42);
int main() { return r.n; }
