/* cf-test
purpose = "Retain the declared type for both class constants that share an alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_constant;
int main() {
  using Y = X<int>;
  return Y::a + Y::b;
}
