/* cf-test
purpose = "Do not discard const from the pointee of a dependent class alias."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_drop_const.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_self_drop_const;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
