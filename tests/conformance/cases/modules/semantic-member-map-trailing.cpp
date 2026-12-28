/* cf-test
purpose = "Use an alias from the enclosing class in an imported trailing requires-clause."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_trailing.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_trailing;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
