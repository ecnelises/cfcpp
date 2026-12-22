/* cf-test
purpose = "The left operand of built-in assignment must be a modifiable lvalue."
clauses = ["dcl.type.cv","expr.ass"]
mode = "diagnose"
code = "E.type.modify"
[cxx26]
clauses = ["dcl.type.cv","expr.assign"]
*/
void f() {
    const int x = 1;
    x = 2; // cf-fail
}
