/* cf-test
purpose = "Compute the contribution of each requirement-local operand independently."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_result_local.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_result_local;
int main() {
  return test<short, char>(); // cf-fail
}
