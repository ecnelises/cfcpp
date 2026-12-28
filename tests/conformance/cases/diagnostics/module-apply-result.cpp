/* cf-test
purpose = "The implicit type is separate from the count of the additional type pack."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_result.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_result;
int main() {
  return test<int>(); // cf-fail
}
