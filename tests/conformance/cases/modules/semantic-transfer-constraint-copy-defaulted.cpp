/* cf-test
purpose = "An unsatisfied defaulted copy constructor does not replace the viable user-provided overload."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_copy_defaulted.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_copy_defaulted;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(y);
  return z.n;
}
