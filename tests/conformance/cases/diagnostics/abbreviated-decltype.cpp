/* cf-test
purpose = "A parameter cannot use decltype(auto) as its placeholder."
clauses = ["dcl.spec.auto", "dcl.fct"]
mode = "diagnose"
code = "E.template.placeholder"
*/
void take(decltype(auto) x); // cf-fail
