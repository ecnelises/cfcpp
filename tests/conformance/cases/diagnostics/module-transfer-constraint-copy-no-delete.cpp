/* cf-test
purpose = "An unsatisfied deleted copy constructor still affects implicit declaration."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_bad_copy_no_delete.cppm"]
mode = "diagnose"
code = "E.copy.deleted"
*/
import semantic_transfer_constraint_bad_copy_no_delete;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(y); // cf-fail
  return z.n;
}
