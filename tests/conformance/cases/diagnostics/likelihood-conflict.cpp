/* cf-test
purpose = "Reject conflicting hints across adjacent attribute lists"
clauses = ["dcl.attr.likelihood"]
mode = "diagnose"
code = "E.attribute.likelihood"
*/
void f() { [[likely]] [[unlikely]] return; } // cf-fail
