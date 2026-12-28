/* cf-test
purpose = "An unsatisfied deleted move assignment operator still affects implicit declaration."
clauses = ["module.import", "class.copy.assign", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_bad_move_assign_no_delete.cppm"]
mode = "diagnose"
code = "E.assign.deleted"
*/
import semantic_transfer_constraint_bad_move_assign_no_delete;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z;
  z = static_cast<Y &&>(y); // cf-fail
  return z.n;
}
