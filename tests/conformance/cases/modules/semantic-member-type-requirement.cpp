/* cf-test
purpose = "Use an alias to form a requires-expression parameter in an imported constraint."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_requirement;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
