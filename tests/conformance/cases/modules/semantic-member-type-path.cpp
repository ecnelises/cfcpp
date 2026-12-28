/* cf-test
purpose = "Resolve a dependent member type through an earlier class alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_path.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_path;
int main() {
  using Y = X<Base>;
  return Y{}.f();
}
