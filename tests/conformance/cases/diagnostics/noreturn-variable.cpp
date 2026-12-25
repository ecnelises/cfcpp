/* cf-test
purpose = "Reject noreturn applied to a block variable"
clauses = ["dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
void f() {
  [[noreturn]] int n; // cf-fail
}
