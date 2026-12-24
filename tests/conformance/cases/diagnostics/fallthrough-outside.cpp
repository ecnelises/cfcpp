/* cf-test
purpose = "Require an enclosing switch"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f() { [[fallthrough]]; } // cf-fail
