/* cf-test
purpose = "An ordinary member compares its enclosing type and the class alias for that type equally."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_member_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_member_alias;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
