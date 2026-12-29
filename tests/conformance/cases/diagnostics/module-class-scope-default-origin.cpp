/* cf-test
purpose = "A dependent default does not collapse its parameter into the preceding one."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_default_origin.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_default_origin;
int main() {
  using R = X<int>;

  return R{}.f(); // cf-fail
}
