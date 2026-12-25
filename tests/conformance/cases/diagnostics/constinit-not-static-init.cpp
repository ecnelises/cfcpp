/* cf-test
purpose = "A writable object with constinit still requires static initialization."
clauses = ["dcl.constinit", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int value();
constinit int answer = value(); // cf-fail
