/* cf-test
purpose = "A leading global qualifier still identifies the selected member, not a different member."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_global.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_static_global;
int main() {
  using R = X<4, 4>;

  return R{}.f(); // cf-fail
}
