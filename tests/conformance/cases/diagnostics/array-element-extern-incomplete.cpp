/* cf-test
purpose = "Inspecting the object size requires a complete element."
clauses = ["basic.types", "expr.sizeof"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
extern S v[2];
auto n = sizeof(v); // cf-fail
int main() { return 42; }
