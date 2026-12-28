/* cf-test
purpose = "Forward a class alias to a named concept in a member template."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_forward.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_forward;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
