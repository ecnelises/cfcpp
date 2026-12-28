/* cf-test
purpose = "Test the actual sizes of all qualified elements."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_const.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_const;
int main() {
  return test<short, char>(); // cf-fail
}
