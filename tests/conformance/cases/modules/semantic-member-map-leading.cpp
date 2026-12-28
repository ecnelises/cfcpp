/* cf-test
purpose = "Bind the class alias in a leading requires-clause on an imported member template."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_leading.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_leading;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
