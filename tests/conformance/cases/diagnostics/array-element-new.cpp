/* cf-test
purpose = "Dynamic array allocation requires a complete class."
clauses = ["basic.types", "expr.new"]
mode = "diagnose"
code = "E.new.type"
*/
struct S;
S *f() { return new S[2]; } // cf-fail
int main() { return 42; }
