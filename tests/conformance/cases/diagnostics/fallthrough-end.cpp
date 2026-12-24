/* cf-test
purpose = "Require a successor label in the same switch"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f(int n) {
  switch (n) {
  case 0: [[fallthrough]]; // cf-fail
  }
}
