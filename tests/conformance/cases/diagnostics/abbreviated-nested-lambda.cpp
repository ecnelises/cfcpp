/* cf-test
purpose = "A lambda's nested callback parameter cannot introduce its own generic parameter."
clauses = ["dcl.fct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.template.placeholder"
*/
auto f = [](void (*cb)(auto), auto y) { return y; }; // cf-fail
