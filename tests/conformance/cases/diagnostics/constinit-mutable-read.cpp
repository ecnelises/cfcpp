/* cf-test
purpose = "Reject the value of a writable constinit integer in a static assertion."
clauses = ["dcl.constinit", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constinit int value = 42;
static_assert(value == 42); // cf-fail
