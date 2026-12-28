/* cf-test
purpose = "A nested requirement inside an imported method can refer to a class alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_nested_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_nested_requirement;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
