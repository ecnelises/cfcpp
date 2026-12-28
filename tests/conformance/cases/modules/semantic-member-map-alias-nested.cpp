/* cf-test
purpose = "Compose an identity alias template and a member alias during ordering."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_nested;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
