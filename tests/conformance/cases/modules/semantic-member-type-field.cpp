/* cf-test
purpose = "Use a class alias for the type of an imported data member."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_field.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_field;
int main() {
  using Y = X<int>;
  return Y{42}.n;
}
