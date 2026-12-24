/* cf-test
purpose = "An entity cannot be implicitly captured solely for an assertion statement."
clauses = ["expr.prim.lambda", "stmt.contract.assert"]
mode = "diagnose"
code = "E.contract.capture"
years = [26]
*/
int main() {
  int i = 2;
  auto f = [&] { contract_assert(i > 0); }; // cf-fail
}
