/* cf-test
purpose = "Distinct class parameters keep distinct identities even when instantiated with the same type."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_positions.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_positions;
int main() {
  using Y = X<int, int>;
  return Y{}.f(0); // cf-fail
}
