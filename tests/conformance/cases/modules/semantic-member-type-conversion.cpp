/* cf-test
purpose = "Construct the target type of a conversion function from a member alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_conversion;
int main() {
  using Y = X<int>;
  return Y{};
}
