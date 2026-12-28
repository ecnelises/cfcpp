/* cf-test
purpose = "A zero array bound in one element prevents substitution of the type argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_extent.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_extent;
int main() {
  return test<0, 2>(); // cf-fail
}
