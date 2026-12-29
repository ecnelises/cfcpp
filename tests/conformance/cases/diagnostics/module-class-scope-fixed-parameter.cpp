/* cf-test
purpose = "A fixed named type differs from a parameter with the same argument."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_fixed_parameter.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_fixed_parameter;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
