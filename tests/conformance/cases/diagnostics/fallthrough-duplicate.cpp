/* cf-test
purpose = "N4861 limits fallthrough to one occurrence per list"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
years = [20]
*/
void f(int n) {
  switch (n) {
  case 1: [[fallthrough, fallthrough]]; // cf-fail
  default: break;
  }
}
