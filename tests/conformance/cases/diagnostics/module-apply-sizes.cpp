/* cf-test
purpose = "Keep the actual sum of the sizes when checking a value fold."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_sizes.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_sizes;
int main() {
  return test<short, char>(); // cf-fail
}
