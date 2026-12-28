/* cf-test
purpose = "Use the class alias for the return type of a member template."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_template.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_template;
int main() {
  using Y = X<int>;
  return Y{}.f(42);
}
