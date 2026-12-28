/* cf-test
purpose = "Recover an lvalue reference from the class alias in a member constraint."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_reference;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
