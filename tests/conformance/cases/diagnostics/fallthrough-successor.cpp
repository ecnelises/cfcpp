/* cf-test
purpose = "The next executed statement cannot be an intervening increment"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
*/
void f(int n) {
  switch (n) {
  case 0:
    [[fallthrough]]; // cf-fail
    ++n;
  default: break;
  }
}
