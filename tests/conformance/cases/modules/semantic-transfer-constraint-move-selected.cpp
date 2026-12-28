/* cf-test
purpose = "The stronger move constructor wins when both requirements hold."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_move_selected.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_move_selected;
int main() {
  using Y = X<long long>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
