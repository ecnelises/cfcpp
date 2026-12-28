/* cf-test
purpose = "Compare a member alias with a qualified dependent type in an imported constraint."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_member_type.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_member_type;
int main() {
  using Y = X<R>;
  return Y{}.f(0);
}
