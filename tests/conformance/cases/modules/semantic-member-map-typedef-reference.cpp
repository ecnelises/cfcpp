/* cf-test
purpose = "Use the abstract reference declarator of a member typedef in a constraint."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_typedef_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_typedef_reference;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
