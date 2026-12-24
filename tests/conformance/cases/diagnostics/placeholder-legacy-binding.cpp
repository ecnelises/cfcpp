/* cf-test
purpose = "Reject repeated decomposition names before C++26."
clauses = ["basic.scope", "dcl.struct.bind"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [20, 23]
*/
int main() {
  int a[] = {1, 2};
  auto [_, _] = a; // cf-fail
}
