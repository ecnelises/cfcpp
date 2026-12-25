/* cf-test
purpose = "Compute row distances and decay a distinct inner array in constant evaluation."
clauses = ["conv.array", "expr.add", "expr.sub", "expr.const"]
mode = "constexpr"
*/
constexpr int a[2][2]{{1,40},{2,42}};
static_assert(&a[1] - &a[0] == 1);
static_assert(a[1][1] == 42);
