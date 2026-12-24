/* cf-test
purpose = "An outer case cannot satisfy an inner fallthrough"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f(int n) {
  switch (n) {
  case 0:
    switch (n) {
    case 0: [[fallthrough]]; // cf-fail
    }
  default: break;
  }
}
