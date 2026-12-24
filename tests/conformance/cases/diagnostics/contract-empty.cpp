/* cf-test
purpose = "An assertion requires a predicate."
clauses = ["stmt.contract.assert"]
mode = "diagnose"
code = "E.contract.predicate"
years = [26]
*/
int main() {
  contract_assert(); // cf-fail
}
