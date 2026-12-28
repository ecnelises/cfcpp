/* cf-test
purpose = "Restore the declared local type from a member alias inside the imported method."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_local.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_local;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
