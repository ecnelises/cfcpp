/* cf-test
purpose = "An absolute namespace qualifier cannot equate different parameters."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_namespace_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_namespace_position;
int main() {
  using R = N::X<int, int>;

  return R{}.f(); // cf-fail
}
