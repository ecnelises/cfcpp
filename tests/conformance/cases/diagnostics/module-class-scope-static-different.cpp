/* cf-test
purpose = "Two static members initialized from equal arguments have different origins."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_different.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_static_different;
int main() {
  using R = X<4, 4>;

  return R{}.f(); // cf-fail
}
