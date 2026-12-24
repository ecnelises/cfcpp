/* cf-test
purpose = "An expansion cannot fall through to an outer switch"
clauses = ["dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
years = [26]
*/
void f(int n) {
  switch (n) {
  case 0:
    template for (int x : {1}) {
      [[fallthrough]]; // cf-fail
    }
  default: break;
  }
}
