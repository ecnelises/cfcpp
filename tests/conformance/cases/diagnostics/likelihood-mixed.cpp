/* cf-test
purpose = "Reject conflicting hints in the same list"
clauses = ["dcl.attr.likelihood"]
mode = "diagnose"
code = "E.attribute.likelihood"
*/
void f() { [[unlikely, likely]] return; } // cf-fail
