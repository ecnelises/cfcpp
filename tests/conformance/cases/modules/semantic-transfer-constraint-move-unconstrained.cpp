/* cf-test
purpose = "Choose an unconstrained move constructor when the only constrained declaration is unsatisfied."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_move_unconstrained.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_move_unconstrained;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
