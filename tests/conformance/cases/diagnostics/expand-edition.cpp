/* cf-test
purpose = "Require C++26 for expansion statements"
clauses = ["stmt.stmt"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
void f() {
  template for (auto n : {1, 2}) {} // cf-fail
}
