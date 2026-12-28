/* cf-test
purpose = "A mismatched sum in a return type constraint rejects the specialization."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bad_result_sizes.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_head_bad_result_sizes;
int main() {
  return eval<Accept, int>(); // cf-fail
}
