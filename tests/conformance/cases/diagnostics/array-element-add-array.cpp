/* cf-test
purpose = "Require a complete array for pointer arithmetic on the whole array."
clauses = ["basic.types", "expr.add"]
mode = "diagnose"
code = "E.type.binary"
*/
struct S;
extern S a[2];
auto f() { return &a + 1; } // cf-fail
int main() { return 42; }
