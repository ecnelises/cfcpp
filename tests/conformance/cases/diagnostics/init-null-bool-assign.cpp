/* cf-test
purpose = "Assigning nullptr to a bool requires a missing implicit conversion."
clauses = ["dcl.init", "conv.bool", "expr.ass"]
mode = "diagnose"
code = "E.type.conversion"
[cxx26]
clauses = ["dcl.init", "conv.bool", "expr.assign"]
*/
void f() { bool b = false; b = nullptr; } // cf-fail
