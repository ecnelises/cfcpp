/* cf-test
purpose = "The stronger copy constructor wins when both requirements hold."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_copy_selected.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_copy_selected;
int main() {
  using Y = X<long long>;
  Y y;
  y.n = 42;
  Y z(y);
  return z.n;
}
