/* cf-test
purpose = "A failed precondition invalidates a required constant expression."
clauses = ["basic.contract.eval", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr int f(int n) pre(n > 0) { return n; } // cf-fail
static_assert(f(-1) == -1);
