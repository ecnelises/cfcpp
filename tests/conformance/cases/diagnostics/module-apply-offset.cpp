/* cf-test
purpose = "An expansion between two fixed values uses each supplied value."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_offset.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_offset;
int main() {
  return test<1, 1>(); // cf-fail
}
