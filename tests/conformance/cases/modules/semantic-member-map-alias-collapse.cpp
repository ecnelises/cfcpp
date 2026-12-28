/* cf-test
purpose = "Collapse a reference to an aliased lvalue reference during ordering."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_collapse.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_collapse;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
