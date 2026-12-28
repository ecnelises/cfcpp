/* cf-test
purpose = "Propagate failure of a dependent concept-id in a nested requirement."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_nested.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_nested;
int main() {
  return eval<Accept, int>(); // cf-fail
}
