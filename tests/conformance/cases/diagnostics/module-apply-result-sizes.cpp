/* cf-test
purpose = "A size mismatch rejects the compound requirement."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_result_sizes.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_result_sizes;
int main() {
  return test<int, char>(); // cf-fail
}
