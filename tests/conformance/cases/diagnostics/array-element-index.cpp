/* cf-test
purpose = "Require completeness for subscripting in decltype."
clauses = ["basic.types", "expr.sub"]
mode = "diagnose"
code = "E.type.binary"
*/
struct S;
extern S v[2];
auto f() -> decltype(v[1]); // cf-fail
int main() { return 42; }
