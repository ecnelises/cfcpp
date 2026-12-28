/* cf-test
purpose = "Skip the more constrained move constructor when its requirement is false."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_move_fallback.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_move_fallback;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
