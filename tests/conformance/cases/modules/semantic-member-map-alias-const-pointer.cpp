/* cf-test
purpose = "Apply const to the aliased pointer instead of its pointee."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_const_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_const_pointer;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
