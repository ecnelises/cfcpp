/* cf-test
purpose = "Reject ambiguous lookup in an unevaluated operand."
clauses = ["basic.scope.scope", "dcl.type.decltype"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  int _ = 1;
  int _ = 2;
  decltype(_) n; // cf-fail
}
