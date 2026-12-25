/* cf-test
purpose = "An attribute following the parameter clause appertains to the function type"
clauses = ["dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
void f() [[noreturn]]; // cf-fail
