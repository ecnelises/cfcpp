/* cf-test
purpose = "Order leading requires-clauses with the same outer type after concept forwarding."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_leading.cppm"]
mode = "run"
result = 42
*/
import semantic_outer_leading;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
