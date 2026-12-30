/* cf-test
purpose = "Diagnose an undeducible reference when all returns are discarded."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "diagnose"
code = "E.deduction.return"
*/
auto &f() { // cf-fail
  if constexpr (false)
    return 4;
}
int main() { return 42; }
