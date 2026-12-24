/* cf-test
purpose = "Reject access to a repeated decomposition name."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  int a[] = {1, 2};
  auto [_, _] = a;
  return _; // cf-fail
}
