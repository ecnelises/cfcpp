/* cf-test
purpose = "An entity cannot be implicitly captured solely for a precondition."
clauses = ["expr.prim.lambda"]
mode = "diagnose"
code = "E.contract.capture"
years = [26]
*/
int i = 1;
int main() {
  int i = 2;
  auto f = [=] pre(i > 0) {}; // cf-fail
}
