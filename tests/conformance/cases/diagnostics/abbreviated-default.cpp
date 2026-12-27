/* cf-test
purpose = "A later declaration cannot introduce a default function argument on an abbreviated template."
clauses = ["dcl.fct", "temp.over.link", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
int add(auto n, int);
int add(auto x, int y = 1) { return x + y; } // cf-fail
