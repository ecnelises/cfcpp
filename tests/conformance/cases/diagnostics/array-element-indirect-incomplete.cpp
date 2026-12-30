/* cf-test
purpose = "Check completeness even through a returned reference."
clauses = ["basic.types", "expr.sizeof"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
extern S (&get())[2];
auto n = sizeof(get()); // cf-fail
int main() { return 42; }
