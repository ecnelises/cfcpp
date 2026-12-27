/* cf-test
purpose = "A nested function type cannot introduce a generic parameter of the enclosing declaration."
clauses = ["dcl.spec.auto", "dcl.fct"]
mode = "diagnose"
code = "E.template.placeholder"
*/
void call(void (*callback)(auto)); // cf-fail
