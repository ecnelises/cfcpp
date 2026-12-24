/* cf-test
purpose = "Keep a separator between two attributes in a list"
clauses = ["dcl.attr.grammar"]
mode = "diagnose"
code = "E.parse"
*/
void f() { [[likely likely]] return; } // cf-fail
