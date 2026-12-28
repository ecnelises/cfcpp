/* cf-test
purpose = "Bind a type query in the default argument of a member template."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_default_value.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_default_value;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
