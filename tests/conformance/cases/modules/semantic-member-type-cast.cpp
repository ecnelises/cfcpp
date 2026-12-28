/* cf-test
purpose = "A static cast in an imported method body can refer to the class alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_cast;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
