/* cf-test
purpose = "An alias of a fixed unsigned scalar supplies the target of an imported cast."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_fixed_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_fixed_cast;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
