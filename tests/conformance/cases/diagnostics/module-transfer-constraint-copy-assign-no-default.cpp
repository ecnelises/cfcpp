/* cf-test
purpose = "An unsatisfied defaulted copy assignment operator is unavailable at the call."
clauses = ["module.import", "class.copy.assign", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_bad_copy_assign_no_default.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_transfer_constraint_bad_copy_assign_no_default;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z;
  z = y; // cf-fail
  return z.n;
}
