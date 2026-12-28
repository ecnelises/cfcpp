/* cf-test
purpose = "Evaluate a class assertion involving an earlier alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_assert.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_assert;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
