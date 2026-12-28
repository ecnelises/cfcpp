/* cf-test
purpose = "An unsatisfied deleted move constructor leaves the weaker candidate callable."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_move_deleted.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_move_deleted;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
