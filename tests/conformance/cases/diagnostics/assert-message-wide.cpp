/* cf-test
purpose = "Reject a prefix on an unevaluated message string."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.string.unevaluated"
years = [26]
*/
static_assert(true, L"hello"); // cf-fail
int main() { return 42; }
