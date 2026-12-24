/* cf-test
purpose = "Require a null statement even before a label"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f(int n) {
  switch (n) {
  case 0: [[fallthrough]] ++n; // cf-fail
  default: break;
  }
}
