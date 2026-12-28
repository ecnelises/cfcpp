/* cf-test
purpose = "Check the actual value of the first imported class constant declared through an alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_bad_constant.cppm"]
mode = "diagnose"
code = "E.static_assert"
*/
import semantic_member_type_bad_constant;
int main() {
  using Y = X<int>;
  static_assert(Y::a == 0); // cf-fail
  return 42;
}
