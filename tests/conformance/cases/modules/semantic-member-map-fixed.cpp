/* cf-test
purpose = "A non-dependent member alias still denotes the fixed type."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_fixed;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
