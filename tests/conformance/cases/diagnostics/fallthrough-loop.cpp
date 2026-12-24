/* cf-test
purpose = "Do not cross a loop iteration even with a constant false condition"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f(int n) {
  switch (n) {
  case 0:
    do {
      [[fallthrough]]; // cf-fail
    } while (false);
  default: break;
  }
}
