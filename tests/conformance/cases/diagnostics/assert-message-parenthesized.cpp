/* cf-test
purpose = "Treat a parenthesized string as a message expression."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.sema"
years = [26]
*/
static_assert(true, ("hello")); // cf-fail
int main() { return 42; }
