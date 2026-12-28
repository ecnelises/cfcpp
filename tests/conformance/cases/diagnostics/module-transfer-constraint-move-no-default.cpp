/* cf-test
purpose = "An unsatisfied defaulted move constructor is unavailable at the call."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_bad_move_no_default.cppm"]
mode = "diagnose"
code = "E.copy.deleted"
*/
import semantic_transfer_constraint_bad_move_no_default;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y)); // cf-fail
  return z.n;
}
