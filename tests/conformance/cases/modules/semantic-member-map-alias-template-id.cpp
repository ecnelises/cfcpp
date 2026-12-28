/* cf-test
purpose = "A class template specialization and a member alias for it have one mapping."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_template_id.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_template_id;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
