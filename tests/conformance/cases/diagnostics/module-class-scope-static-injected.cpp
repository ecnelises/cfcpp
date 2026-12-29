/* cf-test
purpose = "Do not replace a qualified member with the argument used to initialize it."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_injected.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_static_injected;
int main() {
  using R = X<4, 4>;

  return R{}.f(); // cf-fail
}
