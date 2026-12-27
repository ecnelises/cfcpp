/* cf-test
purpose = "A second abbreviated definition cannot redeclare the same template with renamed parameters."
clauses = ["dcl.fct", "temp.over.link", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
int value(auto n) { return n; }
int value(auto x) { return x; } // cf-fail
