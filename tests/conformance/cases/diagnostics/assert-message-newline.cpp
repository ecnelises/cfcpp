/* cf-test
purpose = "Preserve an escaped newline in a concatenated message."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
static_assert(false, "x\n" // cf-fail
                     "y");
int main() { return 42; }
