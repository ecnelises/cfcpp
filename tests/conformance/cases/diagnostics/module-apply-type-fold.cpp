/* cf-test
purpose = "The inner expansion gets a singleton even while its outer operand is selected."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_type_fold.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_type_fold;
int main() {
  return test<int>(); // cf-fail
}
