/* cf-test
purpose = "A requires-expression parameter hides the class alias within a nested requirement."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_requirement_parameter.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_requirement_parameter;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
