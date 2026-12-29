/* cf-test
purpose = "The same member name of two type arguments retains separate origins."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_dependent_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_dependent_position;
int main() {
  using R = X<I, I>;

  return R{}.f(); // cf-fail
}
