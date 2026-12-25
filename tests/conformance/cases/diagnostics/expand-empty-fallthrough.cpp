/* cf-test
purpose = "Diagnose [[fallthrough]] inside an empty template for expansion without an inner switch"
clauses = ["stmt.expand", "dcl.attr.fallthrough"]
mode = "diagnose"
code = "E.attribute.fallthrough"
years = [26]
*/
int f(int n) {
  switch (n) {
    template for (auto x : {}) {
      [[fallthrough]]; // cf-fail
    }
  default:
    return 0;
  }
}
