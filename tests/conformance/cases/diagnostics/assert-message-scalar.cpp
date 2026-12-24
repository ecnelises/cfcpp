/* cf-test
purpose = "Reject an integer as a static assertion message."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.sema"
years = [26]
*/
static_assert(true, 42); // cf-fail
int main() { return 42; }
