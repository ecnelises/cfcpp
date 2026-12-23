/* cf-test
purpose = "An evaluated reference reinterpretation is not a core constant expression."
clauses = ["expr.reinterpret.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int value = 7;
constexpr int x = reinterpret_cast<const int &>(value); // cf-fail
