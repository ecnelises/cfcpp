/* cf-test
purpose = "N4861 permits at most one occurrence per list"
clauses = ["dcl.attr.likelihood"]
mode = "diagnose"
code = "E.attribute.likelihood"
years = [20]
*/
void f() { [[unlikely, unlikely]] return; } // cf-fail
