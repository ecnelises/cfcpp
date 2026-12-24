/* cf-test
purpose = "A non-constant predicate blocks a required constant expression."
clauses = ["basic.contract.eval", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
bool flag = true;
constexpr int f() pre(flag) { return 42; } // cf-fail
static_assert(f() == 42);
