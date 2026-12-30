/* cf-test
purpose = "Check only the selected reference argument."
clauses = ["expr.const", "expr.cond"]
mode = "run"
result = 42
*/
constexpr int ignore(const int &) { return 42; }
constexpr int a[]{42};
static_assert(ignore(false ? a[1] : a[0]) == 42);
int main() { return ignore(a[0]); }
