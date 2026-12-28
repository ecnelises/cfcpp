/* cf-test
purpose = "Preserve the enclosing parameter inside a size query on a class alias."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_size.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_size;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
