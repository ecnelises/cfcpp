/* cf-test
purpose = "A member template type parameter hides the class alias with the same name."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_template_parameter.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_template_parameter;
int main() {
  using Y = X<int>;
  return Y{}.f(99);
}
