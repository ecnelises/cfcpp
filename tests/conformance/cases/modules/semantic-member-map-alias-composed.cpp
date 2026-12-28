/* cf-test
purpose = "Compose a pointer with a previously declared qualified alias."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_composed.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_composed;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
