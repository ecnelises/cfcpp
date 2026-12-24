/* cf-test
purpose = "Reject a branch hint on a local variable"
clauses = ["dcl.attr.likelihood"]
mode = "diagnose"
code = "E.attribute.likelihood"
*/
void f() { [[unlikely]] int n; } // cf-fail
