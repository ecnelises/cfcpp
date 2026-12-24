/* cf-test
purpose = "Forbid argument clauses on fallthrough"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f(int n) {
  switch (n) {
  case 0: [[fallthrough()]]; // cf-fail
  default: break;
  }
}
