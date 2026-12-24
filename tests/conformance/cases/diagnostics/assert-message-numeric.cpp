/* cf-test
purpose = "Reject a numeric escape in an unevaluated message string."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.string.unevaluated"
years = [26]
*/
static_assert(true, "abc\x42"); // cf-fail
int main() { return 42; }
