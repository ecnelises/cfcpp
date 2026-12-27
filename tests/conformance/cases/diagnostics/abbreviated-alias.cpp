/* cf-test
purpose = "A function type alias cannot introduce a generic function parameter."
clauses = ["dcl.spec.auto", "dcl.fct"]
mode = "diagnose"
code = "E.template.placeholder"
*/
using F = int(auto); // cf-fail
