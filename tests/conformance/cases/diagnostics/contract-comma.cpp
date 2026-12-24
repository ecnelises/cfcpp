/* cf-test
purpose = "An unparenthesized comma expression is not a predicate."
clauses = ["stmt.contract.assert", "expr.cond"]
mode = "diagnose"
code = "E.contract.predicate"
years = [26]
*/
int main() {
  contract_assert(true, false); // cf-fail
}
