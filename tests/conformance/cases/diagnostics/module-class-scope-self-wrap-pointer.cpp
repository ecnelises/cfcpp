/* cf-test
purpose = "A pointer within a nested argument changes the mapped type."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_wrap_pointer.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_self_wrap_pointer;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
