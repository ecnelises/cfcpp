/* cf-test
purpose = "A dependent static member is distinct from a literal with the same value."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_fixed.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_static_fixed;
int main() {
  using R = X<4, 4>;

  return R{}.f(); // cf-fail
}
