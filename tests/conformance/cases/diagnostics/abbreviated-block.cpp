/* cf-test
purpose = "An abbreviated function template cannot be declared at block scope."
clauses = ["dcl.fct", "temp.pre"]
mode = "diagnose"
code = "E.template.scope"
*/
void f() {
  int local(auto); // cf-fail
}
