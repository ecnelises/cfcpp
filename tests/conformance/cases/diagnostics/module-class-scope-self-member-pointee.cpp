/* cf-test
purpose = "Keep the position of the referenced parameter beneath a pointer and const."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_member_pointee.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_self_member_pointee;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
