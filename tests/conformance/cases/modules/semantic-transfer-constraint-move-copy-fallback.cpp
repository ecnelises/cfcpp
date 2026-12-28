/* cf-test
purpose = "Use the const copy fallback for an rvalue when the move constructor is unsatisfied."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_move_copy_fallback.cppm"]
mode = "run"
result = 42
*/
import semantic_transfer_constraint_move_copy_fallback;
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
