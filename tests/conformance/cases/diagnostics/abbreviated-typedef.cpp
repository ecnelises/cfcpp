/* cf-test
purpose = "A function typedef cannot introduce a generic function parameter."
clauses = ["dcl.spec.auto", "dcl.fct"]
mode = "diagnose"
code = "E.template.placeholder"
*/
typedef int F(auto); // cf-fail
