/* cf-test
purpose = "Preserve the pointer layer of an alias in the atomic parameter mapping."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_pointer;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
