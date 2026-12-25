/* cf-test
purpose = "Constant initialization does not make a writable floating object usable in a constant expression."
clauses = ["dcl.constinit", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constinit double value = 42.0;
constexpr int answer = int(value); // cf-fail
