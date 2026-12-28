/* cf-test
purpose = "An imported template default can refer to an alias in the surrounding class."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_default_type.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_default_type;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
