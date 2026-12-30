/* cf-test
purpose = "Taking an element address by subscripting still requires its stride."
clauses = ["basic.types", "expr.sub"]
mode = "diagnose"
code = "E.type.binary"
*/
struct S;
extern S v[];
S *f() { return &v[0]; } // cf-fail
int main() { return 42; }
