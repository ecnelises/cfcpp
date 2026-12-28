/* cf-test
purpose = "A later value can make the outer conjunction false."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_value_fold.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_value_fold;
int main() {
  return test<1, 0>(); // cf-fail
}
