/* cf-test
purpose = "A preceding generic parameter does not make a placeholder legal in a nested function type."
clauses = ["dcl.fct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.template.placeholder"
*/
void call(auto x, void (*callback)(auto)); // cf-fail
