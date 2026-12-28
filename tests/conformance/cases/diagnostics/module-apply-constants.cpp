/* cf-test
purpose = "An imported fold must see the actual values of a constant pack."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_constants.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_constants;
int main() {
  return test<2, 2>(); // cf-fail
}
