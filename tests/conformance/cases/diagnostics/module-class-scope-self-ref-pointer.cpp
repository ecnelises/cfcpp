/* cf-test
purpose = "A reference and a pointer nested in different arguments do not subsume each other."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_ref_pointer.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_self_ref_pointer;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
