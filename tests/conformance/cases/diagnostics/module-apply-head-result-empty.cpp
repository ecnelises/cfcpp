/* cf-test
purpose = "A nonempty pack cannot satisfy a constraint requiring only the expression type."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_result_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_result_empty;
int main() {
  return eval<Accept, int>(); // cf-fail
}
