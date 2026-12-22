/* cf-test
purpose = "Integer division by zero is not a core constant expression."
clauses = ["expr.const","expr.mul"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int bad = 1 / 0; // cf-fail
