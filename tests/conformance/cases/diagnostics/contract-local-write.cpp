/* cf-test
purpose = "An assertion sees the surrounding local variables as const."
clauses = ["expr.prim.id.unqual", "stmt.contract.assert"]
mode = "diagnose"
code = "E.type.modify"
years = [26]
*/
int main() {
  int n = 1;
  contract_assert(n++); // cf-fail
}
