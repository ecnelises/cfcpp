/* cf-test
purpose = "Require a complete class for element pointer arithmetic."
clauses = ["basic.types", "expr.add"]
mode = "diagnose"
code = "E.type.binary"
*/
struct S;
extern S a[2];
S *f() { return a + 1; } // cf-fail
int main() { return 42; }
