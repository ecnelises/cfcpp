/* cf-test
purpose = "A fixed substitution is distinct from the injected class even if the instantiated types coincide."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_fixed.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_self_fixed;
int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
